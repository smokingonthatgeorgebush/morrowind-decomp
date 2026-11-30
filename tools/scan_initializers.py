#!/usr/bin/env python3
"""Reconstruct the static-initialiser blocks at the end of each source file.

About 550 of Morrowind's source files include NetImmerse headers whose static
initialisers register NiStream loaders; many also include <iostream>. A file's
initialisers sit right after its code, in the order its headers were
included, so each block is both reconstructible and a marker of where one
source file ends.

  python3 tools/scan_initializers.py --image ...            # report
  python3 tools/scan_initializers.py --image ... --write    # write src/tu/*.cpp + ranges

Recognised shapes (exact bytes, anything else ends a block):
  registration  push create; push "Name"; call RegisterLoader; add esp,8; mov [g],eax; ret
  setup call    call FUN; mov [g],eax; ret                    (only between registrations)
  <iostream>    mov ecx,obj; call [ctor]; push dtor; call atexit; pop ecx; ret  + its dtor

--write produces one file per block (src/tu/tu_<address>.cpp), rewrites
include/ni/NiRegisterLoaders.h with every class seen, and writes
build/tu_ranges.json for find_matches.py --ranges. Only addresses and names
taken from the exe's strings are written, never code bytes.
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import (BUILD, ROOT, SYMBOLS_JSON, fmt_addr, load_index, load_json,  # noqa: E402
                             load_units, open_checked_image, parse_addr)

REGISTER = "?RegisterLoader@NiStream@@SAHPBDP6APAVNiObject@@XZ@Z"
HEADER = ROOT / "include" / "ni" / "NiRegisterLoaders.h"
TU_DIR = ROOT / "src" / "tu"


def classify(img, a: int, n: int, reg_addr: int, imports: dict) -> tuple | None:
    b = img.read(a, n)
    if n == 24 and b[0] == 0x68 and b[5] == 0x68 and b[10] == 0xE8 and b[15:19] == b"\x83\xC4\x08\xA3" and b[23] == 0xC3:
        if (a + 15 + struct.unpack_from("<i", b, 11)[0]) & 0xFFFFFFFF == reg_addr:
            s = img.read(struct.unpack_from("<I", b, 6)[0], 64)
            if 0 in s:
                name = s[:s.index(0)].decode("latin1")
                if name.isidentifier():
                    return ("reg", name)
    if n == 11 and b[0] == 0xE8 and b[5] == 0xA3 and b[10] == 0xC3:
        return ("call", (a + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xFFFFFFFF)
    if n == 23 and b[0] == 0xB9 and b[5:7] == b"\xFF\x15" and b[11] == 0x68 and b[16] == 0xE8 and b[21:23] == b"\x59\xC3":
        imp = imports.get(struct.unpack_from("<I", b, 7)[0], ("", ""))[1]
        if imp in ("??0Init@ios_base@std@@QAE@XZ", "??0_Winit@std@@QAE@XZ"):
            return ("ios", imp)
    if n == 11 and b[0] == 0xB9 and b[5:7] == b"\xFF\x25":
        imp = imports.get(struct.unpack_from("<I", b, 7)[0], ("", ""))[1]
        if imp in ("??1Init@ios_base@std@@QAE@XZ", "??1_Winit@std@@QAE@XZ"):
            return ("iosdtor", imp)
    return None


def find_blocks(img, index: dict[int, int], reg_addr: int) -> list[list[tuple[int, tuple]]]:
    imports = img.imports()
    order = sorted(index.items())
    runs, cur = [], []
    for a, n in order:
        c = classify(img, a, n, reg_addr, imports)
        if c is None:
            if cur:
                runs.append(cur)
            cur = []
        else:
            cur.append((a, c))
    if cur:
        runs.append(cur)
    blocks = []
    for run in runs:
        if not any(c[0] == "reg" for _, c in run):
            continue
        # Split where one file's list ends and the next begins: a class can
        # register only once per file and <iostream> is included once. When
        # either repeats, the new file starts right after the previous file's
        # <iostream> group if it has one (files usually end with it), else at
        # the repeat itself.
        part: list = []
        for a, c in run:
            regs_seen = {x[1] for _, x in part if x[0] == "reg"}
            init_seen = any(x[0] == "ios" and x[1].startswith("??0Init") for _, x in part)
            if part and ((c[0] == "reg" and c[1] in regs_seen) or
                         (c[0] == "ios" and c[1].startswith("??0Init") and init_seen)):
                # the cut must fall after the first occurrence of the repeated item
                first = next(i for i, (_, x) in enumerate(part)
                             if x == c or (c[0] == "ios" and x[0] == "ios" and x[1].startswith("??0Init")))
                cut = len(part)
                while cut - 1 > first and part[cut - 1][1][0] == "call":
                    cut -= 1                      # setup calls open the animation header of the new file
                ios_ends = [i + 1 for i, (_, x) in enumerate(part) if x[0] == "iosdtor" and i + 1 > first]
                if ios_ends and ios_ends[-1] < cut:
                    cut = ios_ends[-1]            # the previous file ended with its <iostream> objects
                blocks.append(part[:cut])
                part = part[cut:]
            part.append((a, c))
        blocks.append(part)
    out = []
    for blk in blocks:
        regs = [i for i, (_, c) in enumerate(blk) if c[0] == "reg"]
        if not regs:
            continue
        # setup calls only count between registrations; <iostream> must be a full pair
        keep = []
        for i, (a, c) in enumerate(blk):
            if c[0] == "call" and not (regs[0] < i < regs[-1]):
                continue
            keep.append((a, c))
        kinds = [c[0] for _, c in keep]
        ok = True
        for i, k in enumerate(kinds):
            if k == "ios" and (i + 1 >= len(kinds) or kinds[i + 1] != "iosdtor"):
                ok = False
        if ok:
            out.append(keep)
    return out


def render(blk, addr_span: tuple[int, int]) -> str:
    lines = [
        f"// Source file ending at {fmt_addr(addr_span[1])} (real name unknown).",
        "//",
        "// Only its static initialisers are reconstructed so far: the NetImmerse",
        "// loader registrations and <iostream> objects from the headers it",
        "// includes, in include order. The code just before",
        f"// {fmt_addr(addr_span[0])} most likely belongs to this file too; add it here",
        "// as it is decompiled.",
        "#include <ni/NiRegisterLoaders.h>",
        "",
    ]
    for _, c in blk:
        if c[0] == "reg":
            lines.append(f"NI_REGISTER_LOADER({c[1]})")
        elif c[0] == "call":
            lines.append(f"static int s_iFUN_{c[1]:08x} = FUN_{c[1]:08x}();")
        elif c[0] == "ios" and c[1].startswith("??0Init"):
            lines.append("#include <iostream>")
    return "\n".join(lines) + "\n"


def render_header(classes: list[str], calls: list[int]) -> str:
    out = ["""// NetImmerse 4.0 stream loader registration.
//
// Every NetImmerse class that can be read from a .nif registers a factory
// with NiStream at start-up. In Morrowind this happens in static
// initialisers that come from the NetImmerse headers, so each source file
// that includes them carries its own copy (about 550 files). Each file lists
// its registrations with NI_REGISTER_LOADER in include order; once the real
// NetImmerse headers are reconstructed, these lines move into them.
//
// Generated by tools/scan_initializers.py from Morrowind.exe.
#ifndef NI_REGISTER_LOADERS_H
#define NI_REGISTER_LOADERS_H

class NiObject;
typedef NiObject* (*NiCreateFunction)();

class NiStream {
public:
    static int RegisterLoader(const char* pcName, NiCreateFunction pfnCreate);
};

#define NI_DECLARE_CREATE(classname) \\
    class classname { public: static NiObject* CreateObject(); };
#define NI_REGISTER_LOADER(classname) \\
    static int s_i##classname##Loader = NiStream::RegisterLoader(#classname, classname::CreateObject);
"""]
    out += [f"NI_DECLARE_CREATE({c})" for c in classes]
    out.append("")
    out.append("// Animation key setup run among the registrations (names unknown).")
    out += [f"int FUN_{a:08x}();" for a in calls]
    out.append("\n#endif // NI_REGISTER_LOADERS_H\n")
    return "\n".join(out)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    img, label = open_checked_image(args.image)
    index = load_index()
    syms = load_json(SYMBOLS_JSON)["symbols"]
    if REGISTER not in syms:
        raise SystemExit(f"{REGISTER} must be named in build/symbols.json first")
    reg_addr = parse_addr(syms[REGISTER])
    blocks = find_blocks(img, index, reg_addr)
    order = sorted(index)
    pos = {a: i for i, a in enumerate(order)}
    claimed = {f.address: u.source for u in load_units() for f in u.functions}

    files, ranges, classes, calls = {}, {}, set(), set()
    nfun = nbytes = 0
    for blk in blocks:
        owners = {claimed[a] for a, _ in blk if a in claimed}
        if len(owners) > 1:
            continue                                   # spans existing units: leave alone
        first, last = blk[0][0], blk[-1][0]
        prev_i = pos[first] - 1
        code_start = order[prev_i] if prev_i >= 0 else first
        src = owners.pop() if owners else f"src/tu/tu_{first:08x}.cpp"
        files[src] = render(blk, (code_start, last + index[last]))
        ranges[src] = [fmt_addr(first), fmt_addr(last + index[last])]
        for _, c in blk:
            if c[0] == "reg":
                classes.add(c[1])
            elif c[0] == "call":
                calls.add(c[1])
        nfun += len(blk) + sum(1 for _, c in blk if c[0] == "ios")
        nbytes += sum(index[a] for a, _ in blk)
    print(f"image: {label}")
    print(f"{len(blocks)} initialiser blocks -> {len(files)} files; {len(classes)} NetImmerse classes, "
          f"{len(calls)} setup calls; about {nfun} functions, {nbytes}+ bytes")
    if not args.write:
        return
    HEADER.parent.mkdir(parents=True, exist_ok=True)
    HEADER.write_text(render_header(sorted(classes), sorted(calls)))
    TU_DIR.mkdir(parents=True, exist_ok=True)
    for src, text in files.items():
        (ROOT / src).write_text(text)
    (BUILD / "tu_ranges.json").write_text(json.dumps(ranges, indent=1) + "\n")
    print(f"wrote {HEADER.relative_to(ROOT)}, {len(files)} sources and build/tu_ranges.json")


if __name__ == "__main__":
    main()
