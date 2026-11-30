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
        flags = base.flags if base else load_json(UNITS_JSON).get("defaults", {}).get("flags", [])
        unit = Unit(src, flags, base.module if base else "game",
                    (base.functions if base else []) + [FunctionEntry(addr, args.name)])
    if unit is None:
        for a, hx, ins in orig:
            print(f"{a:08x}  {hx:24s} {ins}" if args.bytes else f"{a:08x}  {ins}")
        print(f"\n({size} bytes; not listed in any unit yet)")
        return

    name = args.name or next(f.name for f in unit.functions if f.address == addr)
    if not args.no_compile:
        try:
            ok, out = compile_unit(Toolchain.locate(), ROOT / unit.source, unit.obj_path, unit.flags)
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


if __name__ == "__main__":
    main()
