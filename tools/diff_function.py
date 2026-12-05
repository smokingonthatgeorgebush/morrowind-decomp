#!/usr/bin/env python3
"""Show a function's original assembly, and if a unit in build/units.json
lists it, a side-by-side diff against your compiled code.

  python3 tools/diff_function.py 0x00401040
  python3 tools/diff_function.py 0x00401040 --no-compile
  python3 tools/diff_function.py 0x00401040 --size 64     # not in the index

Relocation sites in your build are filled with the addresses they resolve to,
so matching calls and data references line up with the original.
Needs objdump (GNU binutils) for disassembly; falls back to hex otherwise.
"""
from __future__ import annotations

import argparse
import difflib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.coff import CoffObject  # noqa: E402
from mwtools.compare import compare_function  # noqa: E402
from mwtools.msvc import Toolchain, ToolchainMissing, compile_unit  # noqa: E402
from mwtools.project import ROOT, Resolver, load_index, load_units, open_checked_image, parse_addr  # noqa: E402

LINE = re.compile(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*(.*)$")


def disasm(code: bytes, address: int) -> list[tuple[int, str, str]]:
    """[(address, hex bytes, instruction)]"""
    if not shutil.which("objdump"):
        return [(address + i, code[i:i + 8].hex(" "), "") for i in range(0, len(code), 8)]
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(code)
        f.flush()
        out = subprocess.run(["objdump", "-D", "-b", "binary", "-mi386", "-M", "intel",
                              f"--adjust-vma={address:#x}", f.name],
                             capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        m = LINE.match(line)
        if m:
            rows.append((int(m.group(1), 16), m.group(2).strip(), re.sub(r"\s+", " ", m.group(3)).strip()))
    return rows


REGS = ("eax", "ax", "al", "ah", "ebx", "bx", "bl", "bh", "ecx", "cx", "cl", "ch",
       "edx", "dx", "dl", "dh", "esi", "si", "edi", "di", "ebp", "bp", "esp", "sp")
ADDRS = re.compile(r"(?<![0-9a-f])0x[0-9a-f]+|\b[0-9a-f]{6,}\b")
OFFS = re.compile(r"\[[a-z]{2,3}(?:\+[a-z0-9]+(?:\*[0-9]+)?)?\+0x[0-9a-f]+\]")


def _norm(txt: str, regs: bool, offs: bool) -> str:
    if offs:
        txt = OFFS.sub("[BASE+OFF]", txt)
    else:
        # normalise addresses only outside brackets: offsets inside them
        # must stay visible so "stack offset / frame layout" can fire
        parts = re.split(r"(\[[^\]]*\])", txt)
        txt = "".join(ADDRS.sub("ADDR", p) if not p.startswith("[") else p for p in parts)
    if regs:
        for r in REGS:
            txt = re.sub(rf"\b{r}\b", "REG", txt)
    return ADDRS.sub("ADDR", txt) if offs else txt


def classify(a: str | None, b: str | None) -> str:
    """Why this diff line differs."""
    if a is None or not a.strip():
        return "missing: the original has an instruction ours does not"
    if b is None or not b.strip():
        return "extra: ours has an instruction the original does not"
    ma = a.split()[0]
    mb = b.split()[0]
    if ma != mb:
        return f"different instruction ({ma} vs {mb})"
    if ma.startswith("j") or ma in ("call", "loop", "loope", "loopne"):
        if ADDRS.sub("ADDR", a) == ADDRS.sub("ADDR", b):
            return "branch/call target (layout)"
        return "operand differs"
    if _norm(a, True, False) == _norm(b, True, False):
        return "register allocation"
    if _norm(a, False, True) == _norm(b, False, True):
        return "stack offset / frame layout"
    return "operand differs"


def diagnose(orig, ours, res) -> None:
    """Summarise why a function does not match yet, by mismatch category."""
    counts: dict[str, int] = {}
    shown: list[tuple[str, str, str]] = []
    a_txt = [i[2] for i in orig]
    b_txt = [i[2] for i in ours]
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a_txt, b_txt, autojunk=False).get_opcodes():
        if op == "equal":
            continue
        for k in range(max(i2 - i1, j2 - j1)):
            a = a_txt[i1 + k] if i1 + k < i2 else None
            b = b_txt[j1 + k] if j1 + k < j2 else None
            kind = classify(a, b)
            counts[kind] = counts.get(kind, 0) + 1
            if len(shown) < 6:
                shown.append((kind, a or "", b or ""))
    if not counts:
        print("\nDiagnosis: no instruction differences (only relocations may remain).")
        return
    total = sum(counts.values())
    print(f"\nDiagnosis ({total} differing lines):")
    print("  First mismatches (the rest is usually cascade from these):")
    for kind, a, b in shown:
        print(f"    {kind:44s}  orig: {a}   ours: {b}")
    print("\n  All categories:")
    for kind, n in sorted(counts.items(), key=lambda x: -x[1]):
        print(f"    {n:4} {kind}")
    structural = any(k for k in counts if k.startswith(("different", "missing", "extra", "operand")))
    if structural:
        print("\n  -> Code structure still differs. Start at the first structural"
              "\n     mismatch above and fix the C++ construct that produces it.")
    elif "stack offset / frame layout" in counts:
        print("\n  -> Logic matches; the stack frame differs. Check local variable"
              "\n     declaration order and lifetimes against the original's.")
    else:
        print("\n  -> Logic matches; only register allocation differs. Allocation is"
              "\n     function-wide: finish the structural fixes elsewhere and this"
              "\n     usually converges on its own.")
    bad_relocs = [r for r in res.relocs if r.status not in ("ok", "literal")]
    if bad_relocs:
        print(f"\n  {len(bad_relocs)} relocation(s) to fix (see below): name them in"
              "\n  build/symbols.json, or the referenced code differs.")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("address")
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--size", type=int, help="bytes to show if the address is not in the index")
    ap.add_argument("--no-compile", action="store_true")
    ap.add_argument("--bytes", action="store_true", help="also show instruction bytes")
    ap.add_argument("--source", help="diff against this source file even if it is not in units.json yet")
    ap.add_argument("--name", help="with --source: the function's decorated name in that object")
    args = ap.parse_args()

    img, _ = open_checked_image(args.image)
    addr = parse_addr(args.address)
    index = load_index()
    size = args.size or index.get(addr)
    if size is None:
        raise SystemExit(f"{addr:#x} is not in build/function_index.json; pass --size")
    orig = disasm(img.read(addr, size), addr)
    ref_names = os.environ.get("MW_REF_NAMES")      # optional local {address: name} JSON
    if ref_names and Path(ref_names).is_file():
        ref = json.loads(Path(ref_names).read_text()).get(f"0x{addr:08x}")
        if ref:
            print(f"reference name: {ref}\n")

    units = load_units()
    unit = next((u for u in units for f in u.functions if f.address == addr), None)
    if args.source:
        from mwtools.project import FunctionEntry, Unit, UNITS_JSON, load_json
        src = Path(args.source).resolve().relative_to(ROOT).as_posix()
        base = next((u for u in units if u.source == src), None)
        defaults = load_json(UNITS_JSON).get("defaults", {})
        flags = base.flags if base else defaults.get("flags", [])
        compiler = base.compiler if base else defaults.get("compiler", "vc6")
        unit = Unit(src, flags, base.module if base else "game",
                    (base.functions if base else []) + [FunctionEntry(addr, args.name)],
                    compiler=compiler)
    if unit is None:
        for a, hx, ins in orig:
            print(f"{a:08x}  {hx:24s} {ins}" if args.bytes else f"{a:08x}  {ins}")
        print(f"\n({size} bytes; not listed in any unit yet)")
        return

    name = args.name or next(f.name for f in unit.functions if f.address == addr)
    if not args.no_compile:
        try:
            ok, out = compile_unit(Toolchain.locate(unit.compiler), ROOT / unit.source,
                                   unit.obj_path, unit.flags)
        except ToolchainMissing as e:
            raise SystemExit(f"error: {e}")
        if not ok:
            raise SystemExit(out)
    obj = CoffObject(str(unit.obj_path))
    resolver = Resolver.from_project(img, units)
    res = compare_function(img, obj, name, addr, resolver, index, Resolver.unit_local(unit))
    if res.status == "missing":
        raise SystemExit(res.message)
    blob = bytearray(obj.function(name).data[:res.size])
    for rc in res.relocs:            # show resolved values so equal references line up
        val = rc.expected if rc.expected is not None else rc.original
        struct.pack_into("<I", blob, rc.offset, val)
    ours = disasm(bytes(blob), addr)

    a_txt = [i for _, _, i in orig]
    b_txt = [i for _, _, i in ours]
    width = max([len(t) for t in a_txt] + [30])
    print(f"{'original':{width + 10}s}   ours ({unit.source})")
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a_txt, b_txt, autojunk=False).get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            a = orig[i1 + k] if i1 + k < i2 else None
            b = ours[j1 + k] if j1 + k < j2 else None
            mark = " " if op == "equal" else "!"
            left = f"{a[0]:08x}  {a[2]}" if a else ""
            right = f"{b[0]:08x}  {b[2]}" if b else ""
            print(f"{left:{width + 10}s} {mark} {right}")
    print(f"\n{res.status.upper()}: {res.message or 'identical'}")
    for rc in res.relocs:
        if rc.status not in ("ok", "literal"):
            print(f"  +{rc.offset:#06x} {rc.type} {rc.symbol}: {rc.status} ({rc.note})")
    if res.status != "match":
        diagnose(orig, ours, res)


if __name__ == "__main__":
    main()
