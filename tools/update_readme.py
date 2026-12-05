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
from progress import ASM_SOURCES, GENERATED_SOURCES, VENDOR_SOURCES  # noqa: E402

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
        src = source_of.get(a, "")
        if src in VENDOR_SOURCES:
            kind = "vendor"
        elif src in ASM_SOURCES:
            kind = "asm-matched"
        elif src in GENERATED_SOURCES or src.startswith("src/game/folded_"):
            kind = "generated"
        elif src.startswith("src/tu/"):
            kind = "initialisers"
        elif src.startswith("src/"):
            kind = "hand-written"
        else:
            kind = "other"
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
    hand = s["by_kind"]["hand-written"]
    generated = s["by_kind"]["generated"]
    asm = s["by_kind"]["asm-matched"]
    vendor = s["by_kind"]["vendor"]
    initial = s["by_kind"]["initialisers"]
    ni = s["by_module"]["netimmerse"]
    zlib = s["by_module"]["zlib"]
    jpeg = s["by_module"]["libjpeg"]
    lines = [
        START,
        "| | |",
        "|---|---|",
        _row("Target", "`Morrowind.exe` 1.6.1820 (GOTY), x86, linked with Visual C++ 6.0"),
        _row("Functions found", f"{s['total_functions']:,} (`build/function_index.json`: heuristic scan merged with Ghidra 12.2, cross-checked against MWSE)"),
        _row("Code in scope", f"{total_bytes:,} bytes"),
        _row("Source files found", f"{s['tu_files']:,} original `src/tu/` blocks; {s['units']:,} units in the recipe"),
        _row("Game code hand-written", f"**{hand['functions']:,} functions, {hand['bytes']:,} bytes ({_share(hand['bytes'], total_bytes)})** — includes the zlib and libjpeg functions below — actual hand-decompiled C++ in `src/`, up to the 5,492-byte `UI_GetPaletteColour`"),
        _row("Generated C++ wrappers", f"**{generated['functions']:,} functions, {generated['bytes']:,} bytes ({_share(generated['bytes'], total_bytes)})** — template-generated getters/setters/constructors from the repository generators"),
        _row("Asm-matched thunks/routines", f"**{asm['functions']:,} functions, {asm['bytes']:,} bytes ({_share(asm['bytes'], total_bytes)})** — exact naked-asm bodies for tiny wrappers and library/CRT thunks; byte-correct, but not high-level decompilation"),
        _row("Vendor MMX routines", f"**{vendor['functions']:,} functions, {vendor['bytes']:,} bytes ({_share(vendor['bytes'], total_bytes)})** — approved Intel/D3DX sources under their own notices; not hand-written"),
        _row("Static initialisers", f"**{initial['functions']:,} functions, {initial['bytes']:,} bytes ({_share(initial['bytes'], total_bytes)})** — the original compiler-generated `NI_REGISTER_LOADER` / RTTI / `<iostream>` boilerplate in `src/tu/`"),
        _row("NetImmerse hand-written", f"**{ni['functions']:,} functions, {ni['bytes']:,} bytes ({_share(ni['bytes'], total_bytes)})**"),
        _row("zlib 1.1.3", f"**21/21 linked functions matched** (7,556 bytes) with VC7.1 `/O2 /Os /G5`; the other 74 source functions were link-eliminated (see [docs/zlib.md](docs/zlib.md))"),
        _row("IJG libjpeg 6a", f"**{jpeg['functions']:,} linked functions matched** ({jpeg['bytes']:,} bytes); Microsoft `jpglib6a` build, MMX IDCT notes in [docs/libjpeg.md](docs/libjpeg.md)"),
        _row("Matched in total", f"**{s['matched_functions']:,} functions, {s['matched_bytes']:,} bytes ({_share(s['matched_bytes'], total_bytes, 1)})** in {s['units']:,} source files"),
        END,
    ]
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
