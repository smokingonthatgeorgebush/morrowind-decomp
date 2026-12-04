#!/usr/bin/env python3
"""Suggest the next functions to decompile.

Lists unmatched functions from build/function_index.json, biggest first,
annotated with MWSE names from $MW_REF_NAMES (a {"0xADDRESS": "Name"} JSON
file, optional) and the address region they live in. An agent or a swarm
worker picks a target from this list and claims it in a GitHub issue.

Examples:
  python3 tools/next_targets.py                  # top 20
  python3 tools/next_targets.py --count 50 --min-size 200
  python3 tools/next_targets.py --json           # machine-readable
  python3 tools/next_targets.py 0x004f73e0       # everything we know about one address
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import INDEX_JSON, UNITS_JSON, fmt_addr, load_json, parse_addr  # noqa: E402

# The executable's sections (docs/target.md), used to tell agents where a
# function lives so they can pick a subsystem they recognise.
REGIONS = [
    ("game code",           0x00401000, 0x00679000),
    ("zlib",                0x00679000, 0x00694000),
    ("library (no /Ob2)",   0x00694000, 0x006A2000),
    ("CRT / import thunks", 0x006A2000, 0x00737000),
    ("TAKEOUT_ section",    0x00737000, 0x00740000),
    ("data (not code)",     0x00740000, 0x00800000),
]


def region_of(address: int) -> str:
    for name, lo, hi in REGIONS:
        if lo <= address < hi:
            return name
    return "unknown"


def load_names() -> dict[int, str]:
    path = os.environ.get("MW_REF_NAMES")
    if not path or not Path(path).is_file():
        return {}
    try:
        raw = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {}
    return {parse_addr(k): v for k, v in raw.items()}


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("address", nargs="?", help="show details for one function")
    ap.add_argument("--count", type=int, default=20, help="how many to list (default 20)")
    ap.add_argument("--min-size", type=int, default=0, help="only functions of at least this many bytes")
    ap.add_argument("--asm", action="store_true", help="list functions currently matched only by generated asm bodies")
    ap.add_argument("--json", action="store_true", help="machine-readable output")
    args = ap.parse_args()

    index = load_json(INDEX_JSON)["functions"]
    units = load_json(UNITS_JSON)
    matched = {parse_addr(f["address"]) for u in units["units"] for f in u["functions"]}
    names = load_names()

    if args.asm:
        sizes = {parse_addr(a): size for a, size in index}
        asm_sources = {u["source"] for u in units["units"]
                       if u["source"].startswith("src/asm/") or u["source"] == "src/game/delay_stubs.cpp"}
        rows = []
        for u in units["units"]:
            if u["source"] not in asm_sources:
                continue
            for f in u["functions"]:
                a = parse_addr(f["address"])
                rows.append({"address": fmt_addr(a), "size": sizes.get(a, 0),
                             "region": region_of(a), "name": names.get(a, ""),
                             "source": u["source"], "symbol": f["name"]})
        rows.sort(key=lambda r: (-r["size"], r["address"]))
        if args.json:
            print(json.dumps(rows, indent=1))
            return
        print(f"{len(rows)} functions matched only by generated asm. Rewrite these in C, largest first:\n")
        print(f"{'address':11} {'size':>7}  {'source':22} name")
        for r in rows[:args.count]:
            print(f"{r['address']:11} {r['size']:7}  {r['source']:22} {r['name']}")
        return

    unmatched = [(parse_addr(a), size) for a, size in index if parse_addr(a) not in matched]
    unmatched.sort(key=lambda x: -x[1])

    if args.address:
        addr = parse_addr(args.address)
        size = next((s for a, s in index if parse_addr(a) == addr), None)
        if size is None:
            sys.exit(f"{fmt_addr(addr)}: not a function start in {INDEX_JSON.name}")
        print(f"{fmt_addr(addr)}  {size} bytes  [{region_of(addr)}]")
        print(f"  matched: {addr in matched}")
        print(f"  name:    {names.get(addr, '(none in MW_REF_NAMES)')}")
        sys.exit(0)

    rows = []
    for addr, size in unmatched:
        if size < args.min_size:
            break
        rows.append({"address": fmt_addr(addr), "size": size,
                     "region": region_of(addr), "name": names.get(addr, "")})
        if len(rows) >= args.count:
            break

    if args.json:
        print(json.dumps(rows, indent=1))
        return

    total = len(unmatched)
    total_bytes = sum(s for _, s in unmatched)
    print(f"{total} unmatched functions ({total_bytes} bytes). Top {len(rows)} by size:\n")
    print(f"{'address':11} {'size':>7}  {'region':22} name")
    for r in rows:
        print(f"{r['address']:11} {r['size']:7}  {r['region']:22} {r['name']}")


if __name__ == "__main__":
    main()
