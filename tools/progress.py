#!/usr/bin/env python3
"""Turn match results into the numbers the website shows.

  python3 tools/build_and_match.py --image ... --out build/results.json
  python3 tools/progress.py --results build/results.json

Writes site/data/progress.json and adds today's point to site/data/history.json.
Only addresses, sizes and counts are written; never code bytes.
Without --results it writes the totals with zero matches.
"""
from __future__ import annotations

import argparse
import sys
import time
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import INDEX_JSON, ROOT, load_json, load_units, parse_addr, save_json  # noqa: E402

DATA = ROOT / "site" / "data"


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--results", help="JSON written by build_and_match.py --out")
    ap.add_argument("--no-history", action="store_true", help="do not add a point to history.json")
    args = ap.parse_args()

    index_doc = load_json(INDEX_JSON)
    index = {parse_addr(a): n for a, n in index_doc["functions"]}
    sections = {name: (parse_addr(lo), parse_addr(hi)) for name, (lo, hi) in index_doc.get("sections", {}).items()}

    def section_of(a: int) -> str:
        return next((n for n, (lo, hi) in sections.items() if lo <= a < hi), "?")

    matched: dict[int, dict] = {}
    if args.results:
        for f in load_json(Path(args.results))["functions"]:
            a = parse_addr(f["address"])
            if f["status"] == "match" and a in index:
                matched[a] = f

    by_section = defaultdict(lambda: {"functions": 0, "bytes": 0, "matched_functions": 0, "matched_bytes": 0})
    for a, n in index.items():
        s = by_section[section_of(a)]
        s["functions"] += 1
        s["bytes"] += n
        if a in matched:
            s["matched_functions"] += 1
            s["matched_bytes"] += n
    by_module = defaultdict(lambda: {"functions": 0, "bytes": 0})
    for a, f in matched.items():
        by_module[f.get("module", "game")]["functions"] += 1
        by_module[f.get("module", "game")]["bytes"] += index[a]

    now = time.gmtime()
    progress = {
        "generated": time.strftime("%Y-%m-%dT%H:%M:%SZ", now),
        "target": index_doc.get("target", "Morrowind.exe 1.6.1820"),
        "total": {"functions": len(index), "bytes": sum(index.values())},
        "matched": {"functions": len(matched), "bytes": sum(index[a] for a in matched)},
        "units": len(load_units()),
        "by_section": [{"section": k, **v} for k, v in sorted(by_section.items())],
        "by_module": [{"module": k, **v} for k, v in sorted(by_module.items(), key=lambda kv: -kv[1]["bytes"])],
    }
    DATA.mkdir(parents=True, exist_ok=True)
    save_json(DATA / "progress.json", progress)

    if not args.no_history:
        hist_path = DATA / "history.json"
        history = load_json(hist_path) if hist_path.exists() else []
        day = time.strftime("%Y-%m-%d", now)
        history = [h for h in history if h["date"] != day]
        history.append({"date": day, "matched_bytes": progress["matched"]["bytes"],
                        "matched_functions": progress["matched"]["functions"]})
        history.sort(key=lambda h: h["date"])
        save_json(hist_path, history)

    t, m = progress["total"], progress["matched"]
    print(f"{m['functions']}/{t['functions']} functions, {m['bytes']}/{t['bytes']} bytes "
          f"({100 * m['bytes'] / max(1, t['bytes']):.3f}%)")


if __name__ == "__main__":
    main()
