#!/usr/bin/env python3
"""Re-derive the recipe entries of some source files from scratch.

Needed after changing a header that many files include: VC6 numbers its
compiler-generated functions (static initialisers, _$E123) per file, so a
header change can renumber them even though the code is identical. This
tool re-finds every function of the given files by its bytes and verifies
it again, within the address range the file already covers:

  python3 tools/rederive_units.py src/tu/*.cpp            # report
  python3 tools/rederive_units.py src/tu/*.cpp --apply    # rewrite the entries

For each file the range is its current entries plus any range listed for it
in build/tu_ranges.json, rtti_ranges.json or ui_ranges.json. A file whose re-derived
match count would be lower than before keeps its old entries (and is
reported), so nothing is lost silently.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import BUILD, ROOT, UNITS_JSON, fmt_addr, load_index, load_json, parse_addr  # noqa: E402


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sources", nargs="+")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=8)
    args = ap.parse_args()

    srcs = [Path(s).resolve().relative_to(ROOT).as_posix() for s in args.sources]
    data = load_json(UNITS_JSON)
    entries = {e["source"]: e for e in data["units"]}
    index = load_index()
    extra = {}
    for f in ("tu_ranges.json", "rtti_ranges.json", "ui_ranges.json", "iostream_ranges.json", "iostream_ob1_ranges.json"):
        if (BUILD / f).exists():
            for k, (lo, hi) in load_json(BUILD / f).items():
                lo, hi = parse_addr(lo), parse_addr(hi)
                if k in extra:
                    lo, hi = min(lo, extra[k][0]), max(hi, extra[k][1])
                extra[k] = (lo, hi)
    ranges, before = {}, {}
    for s in srcs:
        addrs = [parse_addr(f["address"]) for f in entries.get(s, {}).get("functions", [])]
        lo = min(addrs + ([extra[s][0]] if s in extra else []), default=None)
        hi = max([a + index.get(a, 0) for a in addrs] + ([extra[s][1]] if s in extra else []), default=None)
        if lo is None:
            continue
        ranges[s] = [fmt_addr(lo), fmt_addr(hi)]
        before[s] = len(entries.get(s, {}).get("functions", []))

    # run find_matches against a recipe without these files' entries
    backup = UNITS_JSON.read_text()
    trimmed = dict(data)
    trimmed["units"] = [e for e in data["units"] if e["source"] not in ranges]
    with tempfile.TemporaryDirectory() as t:
        rfile = Path(t) / "ranges.json"
        rfile.write_text(json.dumps(ranges))
        UNITS_JSON.write_text(json.dumps(trimmed, indent=2) + "\n")
        try:
            cmd = [sys.executable, str(ROOT / "tools" / "find_matches.py"), *ranges, "--ranges", str(rfile),
                   "-j", str(args.jobs), "--apply"]
            out = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True).stdout
        except BaseException:
            UNITS_JSON.write_text(backup)
            raise
        derived = load_json(UNITS_JSON)
        UNITS_JSON.write_text(backup)

    new_entries = {e["source"]: e for e in derived["units"]}
    worse = [s for s in ranges if len(new_entries.get(s, {}).get("functions", [])) < before[s]]
    total_before = sum(before.values())
    total_after = sum(len(new_entries.get(s, {}).get("functions", [])) for s in ranges if s not in worse)
    total_after += sum(before[s] for s in worse)
    print(f"{len(ranges)} files: {total_before} functions before, {total_after} after"
          + (f"; {len(worse)} files kept their old entries: {worse[:5]}" if worse else ""))
    if not args.apply:
        print("(dry run: add --apply to rewrite the entries)")
        return
    final = load_json(UNITS_JSON)
    final["units"] = [e for e in final["units"] if e["source"] not in ranges or e["source"] in worse]
    final["units"] += [new_entries[s] for s in ranges if s not in worse and s in new_entries]
    final["units"].sort(key=lambda e: e["source"])
    UNITS_JSON.write_text(json.dumps(final, indent=2) + "\n")
    # symbols learned along the way are already in build/symbols.json (find_matches --apply)
    print("wrote build/units.json")


if __name__ == "__main__":
    main()
