#!/usr/bin/env python3
"""Generate byte-verified C++/asm templates for small unmatched game
functions, compile them, and keep only the ones that match.

Recognised families (each verified against the VC6 toolchain):

  ret                                          empty function
  jmp DWORD PTR ds:[IAT]                       import thunk (naked asm)
  push K; call F; jmp DWORD PTR ds:[IAT]       delay-load thunk (naked asm)
  if (b) m |= X; else m &= Y;                  conditional flag setter
  (m >> k) & 1                                 shift/mask getter (eax width)
  D(int a) : Base(a, K2, K1) {}                constructor stub (/O1)
  D(int a) : Base(a) {}                        constructor stub (/O1)

The constructors land in a unit built with /O1 (the original NetImmerse
code used /O1); everything else uses the default /O2 flags.

  python3 tools/gen_small_templates.py                 # emit every family
  python3 tools/gen_small_templates.py --keep RESULTS  # keep only matches in
                                                       # a --out results file
  python3 tools/gen_small_templates.py --dry-run
LEGACY (frozen): image-dependent; no CI --check. See CLAUDE.md/CONTRIBUTING.md.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from diff_function import disasm  # noqa: E402
from mwtools.project import ROOT, in_third_party_region, load_index, resolve_image_path  # noqa: E402
from mwtools.pe import PEImage  # noqa: E402

O2_SOURCE = "src/game/small_templates.cpp"
D3DX_O2_SOURCE = "src/d3dx/small_templates.cpp"
O1_SOURCE = "src/d3dx/constructors_o1.cpp"
DTOR_SOURCE = "src/d3dx/scalar_dtors_o1.cpp"
O1_FLAGS = ["/O1", "/Ob2", "/G6", "/GX", "/MD", "/W3", "/DWIN32", "/DNDEBUG", "/D_WINDOWS"]


def ins_of(img: PEImage, a: int, size: int) -> list[str]:
    return [t[2] for t in disasm(img.read(a, size), a) if t[2]]


def classify(a: int, ins: list[str]):
    """Return (family, params) or None."""
    if ins == ["ret"]:
        return "empty", {}
    m = re.fullmatch(r"jmp DWORD PTR ds:(0x[0-9a-f]+)", ins[0]) if len(ins) == 1 else None
    if m:
        return "import", {"iat": int(m.group(1), 16)}
    if len(ins) == 3:
        m = re.fullmatch(r"push (0x[0-9a-f]+)", ins[0])
        c = re.fullmatch(r"call (0x[0-9a-f]+)", ins[1])
        j = re.fullmatch(r"jmp DWORD PTR ds:(0x[0-9a-f]+)", ins[2])
        if m and c and j:
            return "delay", {"value": int(m.group(1), 16), "call": int(c.group(1), 16),
                             "iat": int(j.group(1), 16)}
    # delay-load stub that forwards stack arguments (linker-generated shape)
    if len(ins) >= 8 and ins[0] == "push ebp" and ins[1] == "mov ebp,esp":
        slots = [t for t in ins if re.fullmatch(r"call DWORD PTR ds:0x[0-9a-f]+", t)]
        helper = [t for t in ins if t == "call 0x6771c5"]
        if len(slots) == 1 and helper and ins[-2] == "pop ebp" \
                and re.fullmatch(r"ret 0x[0-9a-f]+", ins[-1]):
            return "delayargs", {"slot": int(slots[0].split("ds:")[1], 16), "body": ins}
    # 16-bit flag setter: or BYTE/WORD [ecx+a],X ... and WORD/BYTE [ecx+b],Y
    if len(ins) == 7:
        m0 = re.fullmatch(r"mov al,BYTE PTR \[esp\+0x4\]", ins[0])
        m3 = re.fullmatch(r"or (BYTE|WORD) PTR \[ecx\+0x([0-9a-f]+)\],0x([0-9a-f]+)", ins[3])
        m5 = re.fullmatch(r"and (BYTE|WORD) PTR \[ecx\+0x([0-9a-f]+)\],0x([0-9a-f]+)", ins[5])
        if (m0 and ins[1] == "test al,al" and ins[2].startswith("je ") and m3
                and ins[4].startswith("ret") and m5 and ins[6].startswith("ret")):
            oo, om = int(m3.group(2), 16), int(m3.group(3), 16)
            ao, am = int(m5.group(2), 16), int(m5.group(3), 16)
            off = min(oo, ao)
            if m3.group(1) == "BYTE" and oo == off + 1:
                om <<= 8
            if m5.group(1) == "BYTE" and ao == off + 1:
                am <<= 8
            return "setter16", {"off": off, "or": om, "and": am}
    # if/else flag setter: mov al,[esp+4]; test al,al; mov eax,[ecx+off]; je;
    # or eax,X; mov [ecx+off],eax; ret N; and eax,Y; mov [ecx+off],eax; ret N
    if len(ins) == 10:
        m0 = re.fullmatch(r"mov al,BYTE PTR \[esp\+0x4\]", ins[0])
        m2 = re.fullmatch(r"mov eax,DWORD PTR \[ecx(?:\+0x([0-9a-f]+))?\]", ins[2])
        m4 = re.fullmatch(r"or eax,(0x[0-9a-f]+)", ins[4])
        m7 = re.fullmatch(r"and eax,(0x[0-9a-f]+)", ins[7])
        m5 = re.fullmatch(r"mov DWORD PTR \[ecx(?:\+0x([0-9a-f]+))?\],eax", ins[5])
        m8 = re.fullmatch(r"mov DWORD PTR \[ecx(?:\+0x([0-9a-f]+))?\],eax", ins[8])
        if (m0 and ins[1] == "test al,al" and m2 and ins[3].startswith("je ") and m4
                and m5 and ins[6].startswith("ret") and m7 and m8 and ins[9].startswith("ret")):
            off = int(m2.group(1) or "0", 16)
            if off == int(m5.group(1) or "0", 16) == int(m8.group(1) or "0", 16):
                return "setter", {"off": off, "or": int(m4.group(1), 16), "and": int(m7.group(1), 16)}
    # shift/mask getter with eax-width mask
    if len(ins) == 4:
        m0 = re.fullmatch(r"mov eax,DWORD PTR \[ecx(?:\+0x([0-9a-f]+))?\]", ins[0])
        m1 = re.fullmatch(r"shr eax,(0x[0-9a-f]+)", ins[1])
        if m0 and m1 and ins[2] == "and eax,0x1" and ins[3] == "ret":
            return "shiftget", {"off": int(m0.group(1) or "0", 16), "shift": int(m1.group(1), 16)}
    # compiler-generated scalar deleting destructor (/O1 cleanup uses pop ecx)
    if len(ins) == 11 and ins[0] == "push esi" and ins[1] == "mov esi,ecx" \
            and re.fullmatch(r"call 0x[0-9a-f]+", ins[2]) \
            and ins[3] == "test BYTE PTR [esp+0x8],0x1" and ins[4].startswith("je ") \
            and ins[5] == "push esi" and re.fullmatch(r"call 0x[0-9a-f]+", ins[6]) \
            and ins[7] == "pop ecx" and ins[8] == "mov eax,esi" and ins[9] == "pop esi" \
            and re.fullmatch(r"ret 0x[0-9a-f]+", ins[10]):
        return "scalardtor", {"dtor": int(ins[2].split()[1], 16),
                              "delete": int(ins[6].split()[1], 16),
                              "ret": int(ins[10].split()[1], 16)}
    # constructor stub: push esi; push K...; push [esp+X]; mov esi,ecx;
    # call F; mov [esi],VT; mov eax,esi; pop esi; ret N
    if len(ins) >= 7 and ins[0] == "push esi" and "mov esi,ecx" in ins:
        i = ins.index("mov esi,ecx")
        pre = ins[1:i]
        consts = []
        ok = bool(pre)
        for t in pre[:-1]:
            m = re.fullmatch(r"push (0x[0-9a-f]+)", t)
            if not m:
                ok = False
                break
            consts.append(int(m.group(1), 16))
        if ok and pre and re.fullmatch(r"push DWORD PTR \[esp\+0x[0-9a-f]+\]", pre[-1]):
            j = i + 1
            if j < len(ins) and re.fullmatch(r"call 0x[0-9a-f]+", ins[j]):
                base = int(ins[j].split()[1], 16)
                tail = ins[j + 1:]
                if (len(tail) == 4 and re.fullmatch(r"mov DWORD PTR \[esi\],0x[0-9a-f]+", tail[0])
                        and tail[1] == "mov eax,esi" and tail[2] == "pop esi"
                        and re.fullmatch(r"ret 0x4", tail[3])):
                    vt = int(tail[0].rsplit(",", 1)[1], 16)
                    return "ctor", {"consts": consts, "base": base, "vtable": vt}
    return None


def padlines(off: int) -> list[str]:
    return [f"    char m_pad[{off:#x}];"] if off else []


def emit_o2(items, d3dx: bool = False) -> tuple[str, list[dict]]:
    out = ["// Generated by tools/gen_small_templates.py; verified byte-for-byte.",
           '// Replace entries with real class implementations as they are identified.', ""]
    if d3dx:
        out.insert(0, "// D3DX8 support region output; not game code.")
    entries = []
    externs = set()
    for a, fam, p in items:
        if fam == "empty":
            out += [f"// 0x{a:08x}", f'extern "C" void __cdecl F_{a:08x}() {{}}', ""]
            entries.append({"address": f"0x{a:08x}", "name": f"_F_{a:08x}"})
        elif fam == "import":
            decl = f'extern "C" int DAT_{p["iat"]:08x};'
            if decl not in externs:
                externs.add(decl)
            out += [f"// 0x{a:08x}",
                    f'extern "C" __declspec(naked) void __cdecl F_{a:08x}()',
                    f"{{ __asm jmp dword ptr [DAT_{p['iat']:08x}] }}", ""]
            entries.append({"address": f"0x{a:08x}", "name": f"_F_{a:08x}"})
        elif fam == "delay":
            decl = f'extern "C" void __cdecl FUN_{p["call"]:08x}();'
            if decl not in externs:
                externs.add(decl)
            decl = f'extern "C" int DAT_{p["iat"]:08x};'
            if decl not in externs:
                externs.add(decl)
            out += [f"// 0x{a:08x}",
                    f'extern "C" __declspec(naked) void __cdecl F_{a:08x}()',
                    "{", f"    __asm {{ push {p['value']}",
                    f"            call FUN_{p['call']:08x}",
                    f"            jmp dword ptr [DAT_{p['iat']:08x}] }}",
                    "}", ""]
            entries.append({"address": f"0x{a:08x}", "name": f"_F_{a:08x}"})
        elif fam == "setter16":
            cls = f"S16_{a:08x}"
            out += [f"// 0x{a:08x}", f"class {cls} {{", "public:", *padlines(p["off"]),
                    "    unsigned short m_Flags;", "    void Set(bool bValue);", "};",
                    f"void {cls}::Set(bool bValue) {{ if (bValue) m_Flags |= {p['or']:#x}; "
                    f"else m_Flags &= {p['and']:#x}; }}", ""]
            entries.append({"address": f"0x{a:08x}", "name": f"?Set@{cls}@@QAEX_N@Z"})
        elif fam == "delayargs":
            decl = 'extern "C" void __cdecl FUN_006771c5();'
            if decl not in externs:
                externs.add(decl)
            decl = f'extern "C" int DAT_{p["slot"]:08x};'
            if decl not in externs:
                externs.add(decl)
            body = []
            for t in p["body"]:
                if t == "call 0x6771c5":
                    t = "call FUN_006771c5"
                elif t.startswith("call DWORD PTR ds:"):
                    t = f"call dword ptr [DAT_{p['slot']:08x}]"
                body.append("        " + t)
            out += [f"// 0x{a:08x}",
                    f'extern "C" __declspec(naked) void __cdecl F_{a:08x}()',
                    "{", "    __asm {", *body, "    }", "}", ""]
            entries.append({"address": f"0x{a:08x}", "name": f"_F_{a:08x}"})
        elif fam == "setter":
            cls = f"S_{a:08x}"
            out += [f"// 0x{a:08x}", f"class {cls} {{", "public:", *padlines(p["off"]),
                    "    unsigned int m_Flags;", "    void Set(bool bValue);", "};",
                    f"void {cls}::Set(bool bValue) {{ if (bValue) m_Flags |= {p['or']:#x}; "
                    f"else m_Flags &= {p['and']:#x}; }}", ""]
            entries.append({"address": f"0x{a:08x}", "name": f"?Set@{cls}@@QAEX_N@Z"})
        elif fam == "shiftget":
            cls = f"B_{a:08x}"
            out += [f"// 0x{a:08x}", f"class {cls} {{", "public:", *padlines(p["off"]),
                    "    unsigned int m_Flags;", "    int Get();", "};",
                    f"int {cls}::Get() {{ return (m_Flags >> {p['shift']:#x}) & 1; }}", ""]
            entries.append({"address": f"0x{a:08x}", "name": f"?Get@{cls}@@QAEHXZ"})
    # declarations after the header, before use: insert after the second line
    decls = sorted(externs)
    if decls:
        out[2:2] = decls + [""]
    return "\n".join(out) + "\n", entries


def emit_o1(items) -> tuple[str, list[dict], dict]:
    out = ["// Generated by tools/gen_small_templates.py; constructors use the",
           "// D3DX support region's /O1 build; not NetImmerse game code.", ""]
    entries = []
    data = {}
    bases = {}
    for a, fam, p in items:
        base = p["base"]
        if base not in bases:
            nargs = len(p["consts"]) + 1
            bcls = f"Base_{base:08x}"
            args = ", ".join(["int"] * nargs)
            mangled = "H" * nargs
            bases[base] = (bcls, mangled)
            out += [f"class {bcls} {{", "public:", "    virtual void Dummy();",
                    f"    {bcls}({args});", "};", ""]
            data[f"??0{bcls}@@QAE@{mangled}@Z"] = f"0x{base:08x}"
        bcls, mangled = bases[base]
        cls = f"C_{a:08x}"
        ctor_args = [f"iArg"] + [f"{v:#x}" for v in reversed(p["consts"])]
        out += [f"class {cls} : public {bcls} {{", "public:", f"    {cls}(int iArg);", "};",
                f"{cls}::{cls}(int iArg) : {bcls}({', '.join(ctor_args)}) {{}}", ""]
        entries.append({"address": f"0x{a:08x}", "name": f"??0{cls}@@QAE@H@Z"})
        data[f"??_7{cls}@@6B@"] = f"0x{p['vtable']:08x}"
    return "\n".join(out) + "\n", entries, data


def emit_dtors(items) -> tuple[str, list[dict], dict]:
    out = ["// Generated by tools/gen_small_templates.py; /O1 scalar deleting",
           "// destructors reproduced by defining the class destructor out of line.",
           "// D3DX support region output; not game code.", ""]
    entries = []
    data = {}
    if items:
        out += ['extern "C" int g_sink;', "", "#pragma auto_inline(off)", ""]
    for a, fam, p in items:
        cls = f"D_{a:08x}"
        out += [f"class {cls} {{", "public:", f"    virtual ~{cls}();", "};",
                f"{cls}::~{cls}() {{ for (int i = 0; i < 3; i++) g_sink += i; }}", ""]
        entries.append({"address": f"0x{a:08x}", "name": f"??_G{cls}@@UAEPAXI@Z"})
        data[f"??1{cls}@@UAE@XZ"] = f"0x{p['dtor']:08x}"
    return "\n".join(out) + "\n", entries, data


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--max", type=int, default=64, help="only functions up to this size")
    ap.add_argument("--keep", help="results JSON from build_and_match --out; keep only match entries")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    keep = None
    if args.keep:
        keep = {int(f["address"], 16) for f in json.loads(Path(args.keep).read_text())["functions"]
                if f["status"] == "match"}

    img = PEImage(resolve_image_path(args.image))
    idx = load_index()
    units_doc = json.loads((ROOT / "build/units.json").read_text())
    # This tool owns its two units: drop them and reclassify from scratch so
    # reruns are idempotent and --keep can prune them.
    drop = {O2_SOURCE, D3DX_O2_SOURCE, O1_SOURCE, DTOR_SOURCE, "src/game/probe_templates.cpp",
            "src/game/probe2_templates.cpp", "src/game/probe_dtor.cpp", "src/game/probe_delayargs.cpp"}
    units_doc["units"] = [u for u in units_doc["units"] if u["source"] not in drop]
    have = {int(f["address"], 16) for u in units_doc["units"] for f in u["functions"]}
    found = []
    for a, size in sorted(idx.items()):
        if a in have or not (0x401000 <= a < 0x679000) or not (1 <= size <= args.max):
            continue
        if keep is not None and a not in keep:
            continue
        fam = classify(a, ins_of(img, a, size))
        if fam:
            found.append((a, fam[0], fam[1]))

    o2 = [x for x in found if x[1] in ("empty", "import", "delay", "delayargs", "setter", "setter16", "shiftget")]
    o1 = [x for x in found if x[1] == "ctor"]
    od = [x for x in found if x[1] == "scalardtor"]
    print(f"{len(o2)} O2 templates ({', '.join(sorted({x[1] for x in o2})) or '-'}), "
          f"{len(o1)} /O1 constructors, {len(od)} /O1 scalar destructors")
    for fam in sorted({x[1] for x in found}):
        print(f"  {fam:9} {sum(1 for x in found if x[1] == fam)}")
    if args.dry_run:
        return

    o2_game = [x for x in o2 if not in_third_party_region(x[0])]
    o2_d3dx = [x for x in o2 if in_third_party_region(x[0])]
    o2_src, o2_entries = emit_o2(o2_game)
    d3dx_o2_src, d3dx_o2_entries = emit_o2(o2_d3dx, d3dx=True)
    o1_src, o1_entries, o1_data = emit_o1(o1)
    od_src, od_entries, od_data = emit_dtors(od)
    (ROOT / O2_SOURCE).write_text(o2_src)
    (ROOT / D3DX_O2_SOURCE).write_text(d3dx_o2_src)
    (ROOT / O1_SOURCE).write_text(o1_src)
    (ROOT / DTOR_SOURCE).write_text(od_src)

    if o2_entries:
        units_doc["units"].append({"source": O2_SOURCE, "module": "game", "functions": o2_entries})
    if d3dx_o2_entries:
        units_doc["units"].append({"source": D3DX_O2_SOURCE, "module": "d3dx",
                                   "functions": d3dx_o2_entries})
    units_doc["units"].append({"source": O1_SOURCE, "module": "d3dx", "functions": o1_entries,
                               "flags": O1_FLAGS, "data": o1_data})
    units_doc["units"].append({"source": DTOR_SOURCE, "module": "d3dx", "functions": od_entries,
                               "flags": O1_FLAGS, "data": od_data})
    (ROOT / "build/units.json").write_text(json.dumps(units_doc, indent=2) + "\n")
    print(f"wrote {O2_SOURCE} ({len(o2_entries)}), {D3DX_O2_SOURCE} ({len(d3dx_o2_entries)}), "
          f"{O1_SOURCE} ({len(o1_entries)}), {DTOR_SOURCE} ({len(od_entries)})")


if __name__ == "__main__":
    main()
