#!/usr/bin/env python3
"""Reconstruct NetImmerse run-time type information definitions.

Every NetImmerse class (and Bethesda's classes derived from them) defines
    const NiRTTI Class::m_RTTI("Class", &Base::m_RTTI);
with NetImmerse's NiImplementRTTI macro. VC6 turns each into a static
initialiser that calls NiRTTI::NiRTTI and registers a guarded destructor
with atexit. Both are recognised here by their exact bytes:

  init  push &Base::m_RTTI (or push 0); push "Class"; mov ecx,&Class::m_RTTI;
        call NiRTTI::NiRTTI; push dtor; call _atexit; pop ecx; ret
  dtor  mov cl,[guard]; mov al,1; test al,cl; jne done; or cl,al;
        mov [guard],cl; mov ecx,&Class::m_RTTI; jmp NiRTTI::~NiRTTI

  python3 tools/scan_rtti.py --image ...           # report
  python3 tools/scan_rtti.py --image ... --write   # write sources, headers, build/rtti_ranges.json

A definition directly after a file's initialiser block (src/tu) belongs to
that file and is appended to it; others get a file of their own. Writes
include/ni/NiRTTI.h and include/ni/NiClasses.h (every NetImmerse class
seen, used by NiRegisterLoaders.h too). Only names from the exe's strings
and addresses are written, never code bytes.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import (BUILD, ROOT, SYMBOLS_JSON, fmt_addr, load_index, load_json,  # noqa: E402
                             load_units, open_checked_image, parse_addr)

CTOR = "??0NiRTTI@@QAE@PBDPBV0@@Z"
DTOR = "??1NiRTTI@@QAE@XZ"
ATEXIT = "_atexit"
INCLUDE = ROOT / "include" / "ni"


def cstr(img, va: int) -> str | None:
    b = img.read(va, 96)
    return b[:b.index(0)].decode("latin1") if 0 in b else None


def find(img, index: dict[int, int], ctor: int, dtor: int, atexit: int) -> list[dict]:
    out = []
    for a, n in sorted(index.items()):
        if n not in (29, 32):
            continue
        b = img.read(a, n)
        if n == 32 and b[0] == 0x68:
            base_va, o = struct.unpack_from("<I", b, 1)[0], 5
        elif n == 29 and b[0:2] == b"\x6a\x00":
            base_va, o = 0, 2
        else:
            continue
        if not (b[o] == 0x68 and b[o + 5] == 0xB9 and b[o + 10] == 0xE8 and b[o + 15] == 0x68
                and b[o + 20] == 0xE8 and b[o + 25:o + 27] == b"\x59\xC3"):
            continue
        if (a + o + 15 + struct.unpack_from("<i", b, o + 11)[0]) & 0xFFFFFFFF != ctor:
            continue
        if (a + o + 25 + struct.unpack_from("<i", b, o + 21)[0]) & 0xFFFFFFFF != atexit:
            continue
        name = cstr(img, struct.unpack_from("<I", b, o + 1)[0])
        obj = struct.unpack_from("<I", b, o + 6)[0]
        wrapper = struct.unpack_from("<I", b, o + 16)[0]
        d = img.read(wrapper, 31)
        if not (d[0:2] == b"\x8a\x0d" and d[6:8] == b"\xb0\x01" and d[25] == 0xE9
                and (wrapper + 30 + struct.unpack_from("<i", d, 26)[0]) & 0xFFFFFFFF == dtor
                and struct.unpack_from("<I", d, 21)[0] == obj):
            continue
        if not name or not re.fullmatch(r"[A-Za-z_]\w*(::[A-Za-z_]\w*)*", name):
            continue
        out.append({"init": a, "init_size": n, "dtor": wrapper, "name": name, "obj": obj, "base_obj": base_va})
    return out


def class_decls(names: list[str]) -> str:
    """Declarations for every class, nesting A::B inside A."""
    tree: dict[str, list[str]] = {}
    for n in sorted(set(names)):
        parts = n.split("::")
        tree.setdefault(parts[0], [])
        if len(parts) == 2:
            tree[parts[0]].append(parts[1])
    members = "static NiObject* CreateObject(); static const NiRTTI m_RTTI;"
    lines = []
    for outer in sorted(tree):
        inner = "".join(f" class {c} {{ public: {members} }};" for c in sorted(tree[outer]))
        lines.append(f"class {outer} {{ public: {members}{inner} }};")
    return "\n".join(lines)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    img, label = open_checked_image(args.image)
    index = load_index()
    syms = load_json(SYMBOLS_JSON)["symbols"]
    ctor = parse_addr(syms.get(CTOR, "0x006f9850"))
    dtor = parse_addr(syms.get(DTOR, "0x006f9890"))
    atexit = parse_addr(syms[ATEXIT])
    found = find(img, index, ctor, dtor, atexit)
    by_obj = {f["obj"]: f["name"] for f in found}
    missing = {f["base_obj"] for f in found if f["base_obj"] and f["base_obj"] not in by_obj}
    if missing:
        raise SystemExit(f"base RTTI objects without a definition: {[hex(m) for m in missing]}")

    # which file does each definition belong to?
    ranges = {k: (parse_addr(v[0]), parse_addr(v[1])) for k, v in load_json(BUILD / "tu_ranges.json").items()}
    claimed = {f.address: u.source for u in load_units() for f in u.functions}
    order = sorted(index)
    pos = {a: i for i, a in enumerate(order)}
    block_end_owner = {}
    for src, (lo, hi) in ranges.items():
        last = max((a for a in order[pos.get(lo, 0):] if lo <= a < hi), default=None)
        if last is not None:
            block_end_owner[last] = src
    assign: dict[str, list[dict]] = {}
    prev_dtor_owner: dict[int, str] = {}
    for f in found:
        prev = order[pos[f["init"]] - 1]
        src = block_end_owner.get(prev) or prev_dtor_owner.get(prev)
        if src is None:
            src = f"src/tu/tu_{f['init']:08x}.cpp"
        f["file"] = src
        prev_dtor_owner[f["dtor"]] = src
        assign.setdefault(src, []).append(f)

    print(f"image: {label}")
    print(f"{len(found)} RTTI definitions: {sum(1 for s in assign if (ROOT / s).exists())} existing files extended, "
          f"{sum(1 for s in assign if not (ROOT / s).exists())} new files")
    if not args.write:
        for f in found[:10]:
            print(f"  {fmt_addr(f['init'])} {f['name']} : {by_obj.get(f['base_obj'], '-')} -> {f['file']}")
        return

    # headers
    (INCLUDE / "NiRTTI.h").write_text("""// NetImmerse 4.0 run-time type information.
#ifndef NI_RTTI_H
#define NI_RTTI_H

class NiRTTI {
public:
    NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI);
    ~NiRTTI();
};

// NetImmerse's own macros: one m_RTTI object per class.
#define NiImplementRootRTTI(classname) \\
    const NiRTTI classname::m_RTTI(#classname, 0);
#define NiImplementRTTI(classname, baseclassname) \\
    const NiRTTI classname::m_RTTI(#classname, &baseclassname::m_RTTI);

#endif // NI_RTTI_H
""")
    reg = (INCLUDE / "NiRegisterLoaders.h").read_text()
    reg_classes = re.findall(r"^NI_DECLARE_CREATE\((\w+)\)$", reg, re.M)
    names = reg_classes + [f["name"] for f in found]
    # a class with a header of its own (include/ni/<Class>.h) is declared there in full
    full = sorted(n for n in set(names) if "::" not in n and (INCLUDE / f"{n}.h").exists())
    includes = "".join(f"#include <ni/{n}.h>\n" for n in full)
    (INCLUDE / "NiClasses.h").write_text(
        "// Every NetImmerse (and Bethesda NetImmerse-derived) class seen so far, with the\n"
        "// static members the reconstructed code refers to. Generated by tools/scan_rtti.py.\n"
        "#ifndef NI_CLASSES_H\n#define NI_CLASSES_H\n\nclass NiObject;\nclass NiRTTI;\n\n"
        + ("// Classes declared in full in headers of their own.\n" + includes + "\n" if includes else "")
        + class_decls([n for n in names if n not in full]).replace("class NiObject {", "class NiObject {", 1) + "\n\n#endif // NI_CLASSES_H\n")
    reg = re.sub(r"^NI_DECLARE_CREATE\(\w+\)\n", "", reg, flags=re.M)
    if "#include <ni/NiClasses.h>" not in reg:
        reg = reg.replace("class NiObject;\ntypedef", "#include <ni/NiClasses.h>\n\nclass NiObject;\ntypedef", 1)
    (INCLUDE / "NiRegisterLoaders.h").write_text(reg)

    # sources
    rtti_ranges = {}
    for src, items in assign.items():
        path = ROOT / src
        lines = []
        for f in items:
            base = by_obj.get(f["base_obj"])
            lines.append(f"NiImplementRTTI({f['name']}, {base})" if base else f"NiImplementRootRTTI({f['name']})")
        if path.exists():
            text = path.read_text()
            if "#include <ni/NiRTTI.h>" not in text:
                text = text.replace("#include <ni/NiRegisterLoaders.h>\n",
                                    "#include <ni/NiRegisterLoaders.h>\n#include <ni/NiRTTI.h>\n", 1)
            text = text.rstrip("\n") + "\n" + "\n".join(lines) + "\n"
            path.write_text(text)
            lo = ranges.get(src, (items[0]["init"], 0))[0]
        else:
            path.write_text(
                f"// Source file whose static initialisers include the run-time type\n"
                f"// information of {', '.join(f['name'] for f in items)} (real name unknown).\n"
                f"// The code just before {fmt_addr(items[0]['init'])} most likely belongs here.\n"
                "#include <ni/NiClasses.h>\n#include <ni/NiRTTI.h>\n\n" + "\n".join(lines) + "\n")
            lo = items[0]["init"]
        hi = max(f["dtor"] + 31 for f in items)
        rtti_ranges[src] = [fmt_addr(lo), fmt_addr(hi)]
    (BUILD / "rtti_ranges.json").write_text(json.dumps(rtti_ranges, indent=1) + "\n")
    print(f"wrote {len(assign)} sources, include/ni/NiRTTI.h, include/ni/NiClasses.h, build/rtti_ranges.json")


if __name__ == "__main__":
    main()
