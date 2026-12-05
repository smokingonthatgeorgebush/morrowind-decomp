#!/usr/bin/env python3
"""Compile every unit in build/units.json with Visual C++ 6.0 and compare each
listed function, byte for byte, with your Morrowind.exe.

  python3 tools/build_and_match.py --image /path/to/Morrowind.exe
  python3 tools/build_and_match.py --only src/tes3/ --jobs 8 -v
  python3 tools/build_and_match.py --out build/results.json

Exit status is 0 only if every listed function matches.
"""
from __future__ import annotations

import argparse
import json
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.coff import CoffObject  # noqa: E402
from mwtools.compare import Result, compare_function  # noqa: E402
from mwtools.msvc import Toolchain, ToolchainMissing, compile_unit, toolchains_for  # noqa: E402
from mwtools.project import (ROOT, Resolver, Unit, fmt_addr, load_index, load_units,  # noqa: E402
                             open_checked_image)

ICON = {"match": "OK  ", "mismatch": "DIFF", "unresolved": "NAME", "missing": "MISS", "error": "ERR "}


def build_unit(tcs: dict[str, Toolchain] | None, unit: Unit,
               no_compile: bool) -> tuple[Unit, CoffObject | None, str]:
    src = ROOT / unit.source
    if not src.exists():
        return unit, None, f"source file {unit.source} does not exist"
    if not no_compile:
        ok, out = compile_unit(tcs[unit.compiler], src, unit.obj_path, unit.flags)
        if not ok:
            return unit, None, out or "compiler failed without output"
    elif not unit.obj_path.exists():
        return unit, None, f"{unit.obj_path} not built (drop --no-compile)"
    try:
        return unit, CoffObject(str(unit.obj_path)), ""
    except ValueError as e:
        return unit, None, str(e)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--only", help="only units whose source path contains this text")
    ap.add_argument("--jobs", "-j", type=int, default=4, help="parallel compiler processes")
    ap.add_argument("--out", help="write results (addresses and statuses only) to this JSON file")
    ap.add_argument("--no-compile", action="store_true", help="reuse existing objects in build/obj")
    ap.add_argument("-v", "--verbose", action="store_true", help="show relocation details")
    args = ap.parse_args()

    img, label = open_checked_image(args.image)
    units = load_units()
    resolver = Resolver.from_project(img, units)
    index = load_index()
    selected = [u for u in units if not args.only or args.only in u.source]
    if not selected:
        raise SystemExit("no units selected")
    tcs = None
    if not args.no_compile:
        try:
            tcs = toolchains_for(selected)
        except ToolchainMissing as e:
            raise SystemExit(f"error: {e}")

    print(f"image: {label}")
    t0 = time.time()
    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        built = list(pool.map(lambda u: build_unit(tcs, u, args.no_compile), selected))

    results: list[tuple[Unit, Result]] = []
    for unit, obj, err in built:
        print(f"\n{unit.source}  [{' '.join(unit.flags)}]")
        if obj is None:
            print("  build failed:\n    " + err.replace("\n", "\n    "))
            for f in unit.functions:
                results.append((unit, Result(f.name, f.address, "error", message="build failed")))
            continue
        for f in unit.functions:
            r = compare_function(img, obj, f.name, f.address, resolver, index, Resolver.unit_local(unit))
            results.append((unit, r))
            print(f"  {ICON[r.status]} {fmt_addr(f.address)} {f.name}  ({r.size} bytes)"
                  + (f" - {r.message}" if r.message else ""))
            for rc in r.relocs:
                if args.verbose or rc.status in ("bad", "unresolved", "literal-bad"):
                    print(f"         +{rc.offset:#06x} {rc.type:5s} {rc.symbol}: {rc.status}"
                          + (f" ({rc.note})" if rc.note else ""))

    counts: dict[str, int] = {}
    for _, r in results:
        counts[r.status] = counts.get(r.status, 0) + 1
    matched = [r for _, r in results if r.status == "match"]
    print(f"\n{len(results)} functions in {len(selected)} units ({time.time() - t0:.1f}s): "
          + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())))
    print(f"matched bytes: {sum(r.size for r in matched)}")

    suggestions = {rc.symbol: fmt_addr(rc.implied_target)
                   for _, r in results for rc in r.relocs if rc.status == "unresolved"}
    if suggestions:
        print("\nunnamed references (check them, then add to build/symbols.json):")
        print(json.dumps(suggestions, indent=2))

    if args.out:
        Path(args.out).write_text(json.dumps({
            "image": label,
            "generated": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "functions": [{"address": fmt_addr(r.address), "name": r.name, "unit": u.source,
                           "module": u.module, "status": r.status, "size": r.size} for u, r in results],
        }, indent=1) + "\n")
        print(f"wrote {args.out}")
    sys.exit(0 if len(matched) == len(results) else 1)


if __name__ == "__main__":
    main()
