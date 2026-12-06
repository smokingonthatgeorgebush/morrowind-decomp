#!/usr/bin/env python3
"""Render or check the README status table from the recipe.

  python3 tools/update_readme.py --write   # update README.md
  python3 tools/update_readme.py --check   # CI: fail if README is stale

The table is a generated block between the two HTML comments below.  CI runs
--check, so a PR that changes build/units.json must update the README in the
same PR instead of leaving a later "refresh README" commit.
"""
from __future__ import annotations

import argparse
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import ROOT, load_index, load_units  # noqa: E402
from progress import THIRD_PARTY_PUBLIC, source_kind  # noqa: E402

README = ROOT / "README.md"
START = "<!-- status-table:start -->"
END = "<!-- status-table:end -->"


def stats() -> dict:
    index = load_index()
    units = load_units()
    matched = {f.address for u in units for f in u.functions}
    source_of = {f.address: u.source for u in units for f in u.functions}
    module_of = {f.address: u.module for u in units for f in u.functions}
    by_kind = defaultdict(lambda: {"functions": 0, "bytes": 0})
    by_module = defaultdict(lambda: {"functions": 0, "bytes": 0})
    for a in matched:
        b = index.get(a, 0)
        by_module[module_of.get(a, "game")]["functions"] += 1
        by_module[module_of.get(a, "game")]["bytes"] += b
        kind = source_kind(a, source_of.get(a, ""))
        by_kind[kind]["functions"] += 1
        by_kind[kind]["bytes"] += b
    return {
        "total_functions": len(index),
        "total_bytes": sum(index.values()),
        "matched_functions": len(matched),
        "matched_bytes": sum(index.get(a, 0) for a in matched),
        "units": len(units),
        "tu_files": len(list((ROOT / "src" / "tu").rglob("*.cpp"))),
        "by_kind": by_kind,
        "by_module": by_module,
    }


def _row(label: str, value: str) -> str:
    return f"| {label} | {value} |"


def _share(part: int, whole: int, digits: int = 2) -> str:
    return f"{100 * part / max(1, whole):.{digits}f}%"


def render() -> str:
    s = stats()
    total_bytes = s["total_bytes"]
    kind = s["by_kind"]
    hand = kind["hand-written"]
    generated = kind["generated"]
    asm = kind["asm-matched"]
    vendor = kind["vendor"]
    initial = kind["initialisers"]
    ni = kind["netimmerse"]
    third = {name: kind[name] for name in THIRD_PARTY_PUBLIC}
    third_functions = sum(v["functions"] for v in third.values())
    third_bytes = sum(v["bytes"] for v in third.values())
    d3dx = kind["d3dx-support"]
    other = kind["other"]
    lines = [
        START,
        "| | |",
        "|---|---|",
        _row("Target", "`Morrowind.exe` 1.6.1820 (GOTY), x86, linked with Visual C++ 6.0"),
        _row("Functions found", f"{s['total_functions']:,} (`build/function_index.json`: heuristic scan merged with Ghidra 12.2, cross-checked against MWSE)"),
        _row("Code in scope", f"{total_bytes:,} bytes"),
        _row("Source files found", f"{s['tu_files']:,} original `src/tu/` blocks; {s['units']:,} units in the recipe"),
        _row("Game code hand-written", f"**{hand['functions']:,} functions, {hand['bytes']:,} bytes ({_share(hand['bytes'], total_bytes)})** — hand-decompiled game C++ in `src/game/` only, up to the 5,492-byte `UI_GetPaletteColour`; third-party libraries and NetImmerse are separate rows"),
        _row("Generated C++ wrappers", f"**{generated['functions']:,} functions, {generated['bytes']:,} bytes ({_share(generated['bytes'], total_bytes)})** — template-generated getters/setters/constructors from the repository generators"),
        _row("Asm-matched thunks/routines", f"**{asm['functions']:,} functions, {asm['bytes']:,} bytes ({_share(asm['bytes'], total_bytes)})** — exact naked-asm bodies for tiny wrappers and library/CRT thunks; byte-correct, but not high-level decompilation"),
        _row("Vendor MMX routines", f"**{vendor['functions']:,} functions, {vendor['bytes']:,} bytes ({_share(vendor['bytes'], total_bytes)})** — Intel MMX code (Microsoft D3DX build), sourced via nanoFramework (MIT); not hand-written and not counted in the library row below"),
        _row("Third-party libraries (public source)", f"**{third_functions:,} functions, {third_bytes:,} bytes ({_share(third_bytes, total_bytes)})** — zlib 1.1.3, IJG libjpeg 6a and libpng 1.0.5 C, statically linked; detail rows below are included in this total"),
        _row("↳ zlib 1.1.3", f"**{third['zlib']['functions']:,} functions, {third['zlib']['bytes']:,} bytes ({_share(third['zlib']['bytes'], total_bytes)})** — all 21 linked functions matched with VC7.1 `/O2 /Os /G5`; 74 other source functions were link-eliminated (see [docs/zlib.md](docs/zlib.md))"),
        _row("↳ IJG libjpeg 6a (C)", f"**{third['libjpeg']['functions']:,} functions, {third['libjpeg']['bytes']:,} bytes ({_share(third['libjpeg']['bytes'], total_bytes)})** — linked C functions matched with VC7.0 except two VC6 adapters; Microsoft `jpglib6a` build (see [docs/libjpeg.md](docs/libjpeg.md))"),
        *([_row("↳ libpng 1.0.5", f"**{third['libpng']['functions']:,} functions, {third['libpng']['bytes']:,} bytes ({_share(third['libpng']['bytes'], total_bytes)})** — linked read-side functions matched with VC7.0; Microsoft `pnglib` configuration (see [docs/libpng.md](docs/libpng.md))")] if third['libpng']['functions'] else []),
        _row("D3DX8 support code (generated/asm)", f"**{d3dx['functions']:,} functions, {d3dx['bytes']:,} bytes ({_share(d3dx['bytes'], total_bytes)})** — generated/asm helpers inside the statically linked D3DX8 region; not game code, not public-source code"),
        _row("Static initialisers", f"**{initial['functions']:,} functions, {initial['bytes']:,} bytes ({_share(initial['bytes'], total_bytes)})** — the original compiler-generated `NI_REGISTER_LOADER` / RTTI / `<iostream>` boilerplate in `src/tu/`"),
        _row("NetImmerse hand-written", f"**{ni['functions']:,} functions, {ni['bytes']:,} bytes ({_share(ni['bytes'], total_bytes)})** — engine code under `src/ni/`; not counted as game code"),
        _row("Matched in total", f"**{s['matched_functions']:,} functions, {s['matched_bytes']:,} bytes ({_share(s['matched_bytes'], total_bytes, 1)})** in {s['units']:,} source files"),
    ]
    if other["functions"]:
        lines.insert(-1, _row("Other/unclassified", f"**{other['functions']:,} functions, {other['bytes']:,} bytes ({_share(other['bytes'], total_bytes)})**"))
    lines.append(END)
    return "\n".join(lines)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="rewrite the generated block")
    ap.add_argument("--check", action="store_true", help="fail if the generated block is stale")
    args = ap.parse_args()
    if not args.write and not args.check:
        ap.error("pass --write or --check")
    text = README.read_text()
    if START not in text or END not in text:
        raise SystemExit(f"README.md is missing {START} / {END}")
    before, rest = text.split(START, 1)
    _, after = rest.split(END, 1)
    current = START + rest.split(END, 1)[0] + END
    wanted = render()
    if args.check:
        if current != wanted:
            print("README status table is stale. Run: python3 tools/update_readme.py --write", file=sys.stderr)
            for a, b in zip(current.splitlines(), wanted.splitlines()):
                if a != b:
                    print(f"  current: {a}\n  wanted:  {b}", file=sys.stderr)
                    break
            raise SystemExit(1)
        print("README status table is up to date")
        return
    README.write_text(before + wanted + after)
    print("wrote README status table")


if __name__ == "__main__":
    main()
