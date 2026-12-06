#!/usr/bin/env python3
"""Suggest the next functions to decompile.

Lists unmatched functions from build/function_index.json, biggest first,
annotated with MWSE names from $MW_REF_NAMES (a {"0xADDRESS": "Name"} JSON
file, optional) and the address region they live in. An agent or a swarm
worker picks a target from this list and claims it in a GitHub issue.

  --max-size N     only functions at most N bytes
  --has-header     only functions whose class already has include/game/*.h
  --beginner       small, named functions with an existing header, smallest
                   first (implies --has-header and a 256-byte cap)

Examples:
  python3 tools/next_targets.py                  # top 20 by size
  python3 tools/next_targets.py --beginner       # easiest first targets
  python3 tools/next_targets.py --count 50 --min-size 200
  python3 tools/next_targets.py --max-size 48 --has-header
  python3 tools/next_targets.py --json           # machine-readable
  python3 tools/next_targets.py 0x004f73e0       # everything about one address
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import INDEX_JSON, ROOT, UNITS_JSON, fmt_addr, load_json, parse_addr  # noqa: E402

# The executable's sections (docs/target.md), used to tell agents where a
# function lives so they can pick a subsystem they recognise.
REGIONS = [
    ("game code",           0x00401000, 0x00667362),
    ("third-party D3DX8",   0x00667362, 0x00693EC0),
    ("library (no /Ob2)",   0x00693EC0, 0x006A2000),
    ("CRT / import thunks", 0x006A2000, 0x00737000),
    ("TAKEOUT_ section",    0x00737000, 0x00740000),
    ("data (not code)",     0x00740000, 0x00800000),
]
HEADER_DIR = ROOT / "include" / "game"
BEGINNER_MAX_SIZE = 256
# MWSE class names that do not snake-case to a header file.
HEADER_ALIASES = {
    "mobileactor": "mobile.h",
    "mobileplayer": "mobile.h",
    "mobileobject": "mobile.h",
    "mobilecreature": "mobile.h",
    "mobilenpc": "mobile.h",
    "mobileprojectile": "mobile.h",
    "spell": "spell_list.h",
    "spellprojectile": "magic.h",
    "magicsourcecombo": "magic.h",
    "magicsourceinstance": "magic_instance.h",
    "magicinstancecontroller": "magic_instance.h",
    "effect": "magic_effect.h",
    "inventory": "inventory_data.h",
    "equipmentstack": "inventory_data.h",
    "skillstatistic": "statistic.h",
    "scriptcompiler": "script.h",
    "dialogueinfo": "dialogue.h",
    "nondynamicdata": "data_handler.h",
    "recordshandler": "data_handler.h",
    "creature": "actor.h",
    "creatureinstance": "actor.h",
    "npcinstance": "npc.h",
    "npcornpcinstance": "npc.h",
    "containerinstance": "container.h",
    "physicalobject": "object.h",
    "entitylight": "object.h",
    "referencelist": "reference.h",
    "pathgrid": "cell.h",
    "menucontroller": "ui.h",
    "menuinputcontroller": "ui.h",
    "widgetbutton": "ui.h",
    "widgetscrollpane": "ui.h",
    "leveledcreature": "leveled_list.h",
    "leveleditem": "leveled_list.h",
    "misc": "item_data.h",
    "enchantment": "item_data.h",
    "worldcontrollerrendercamera": "world_controller.h",
    "worldcontrollerrendertarget": "world_controller.h",
    "actoranimcontroller": "actor_animation_controller.h",
    "playeranimationcontroller": "actor_animation_controller.h",
}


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


def mwse_class(name: str) -> str:
    """'TES3_MobileObject_set...' -> 'MobileObject'."""
    m = re.match(r"TES3_([A-Za-z0-9]+)_", name or "")
    return m.group(1) if m else ""


def snake_case(cls: str) -> str:
    s = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", cls)
    s = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", s)
    return s.lower()


def unit_class_headers(units: dict) -> dict[str, str]:
    """Class name -> include/game header, learned from matched units."""
    out: dict[str, str] = {}
    for u in units.get("units", []):
        src = u.get("source", "")
        if not (src.startswith("src/game/") and src.endswith(".cpp")):
            continue
        header = "include/game/" + Path(src).stem + ".h"
        if not (ROOT / header).is_file():
            continue
        for f in u.get("functions", []):
            m = re.search(r"([A-Za-z_]\w*)@@", f.get("name", ""))
            if m:
                out.setdefault(m.group(1).lower(), header)
    return out


def header_for_class(cls: str, class_headers: dict[str, str] | None = None) -> str | None:
    """Return the repo-relative header for a class, if one exists."""
    if not cls:
        return None
    key = cls.lower()
    if class_headers and key in class_headers:
        return class_headers[key]
    direct = HEADER_DIR / f"{snake_case(cls)}.h"
    if direct.is_file():
        return f"include/game/{direct.name}"
    alias = HEADER_ALIASES.get(key)
    if alias and (HEADER_DIR / alias).is_file():
        return f"include/game/{alias}"
    return None


def make_row(addr: int, size: int, names: dict[int, str],
             class_headers: dict[str, str]) -> dict:
    name = names.get(addr, "")
    header = header_for_class(mwse_class(name), class_headers) if name else None
    return {"address": fmt_addr(addr), "size": size, "region": region_of(addr),
            "name": name, "header": header or ""}


def main(argv: list[str] | None = None) -> None:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("address", nargs="?", help="show details for one function")
    ap.add_argument("--count", type=int, default=20, help="how many to list (default 20)")
    ap.add_argument("--min-size", type=int, default=0, help="only functions of at least this many bytes")
    ap.add_argument("--max-size", type=int, help="only functions of at most this many bytes")
    ap.add_argument("--has-header", action="store_true",
                    help="only functions whose class has a header in include/game/")
    ap.add_argument("--beginner", action="store_true",
                    help=f"easiest first: named, header exists, <= {BEGINNER_MAX_SIZE} bytes, smallest first")
    ap.add_argument("--asm", action="store_true", help="list functions currently matched only by generated asm bodies")
    ap.add_argument("--json", action="store_true", help="machine-readable output")
    args = ap.parse_args(argv)

    if args.beginner:
        args.has_header = True
        if args.max_size is None:
            args.max_size = BEGINNER_MAX_SIZE

    index = load_json(INDEX_JSON)["functions"]
    units = load_json(UNITS_JSON)
    matched = {parse_addr(f["address"]) for u in units["units"] for f in u["functions"]}
    names = load_names()
    class_headers = unit_class_headers(units)

    if args.has_header and not names:
        sys.exit("--has-header/--beginner need MW_REF_NAMES pointing at a names JSON file")

    if args.asm:
        sizes = {parse_addr(a): size for a, size in index}
        asm_sources = {u["source"] for u in units["units"]
                       if u["source"].startswith("src/asm/") or u["source"] in {"src/game/delay_stubs.cpp", "src/d3dx/delay_stubs.cpp"}}
        rows = []
        for u in units["units"]:
            if u["source"] not in asm_sources:
                continue
            for f in u["functions"]:
                a = parse_addr(f["address"])
                size = sizes.get(a, 0)
                if args.max_size is not None and size > args.max_size:
                    continue
                row = make_row(a, size, names, class_headers)
                row.update({"source": u["source"], "symbol": f["name"]})
                rows.append(row)
        rows.sort(key=lambda r: (r["size"], r["address"]) if args.beginner else (-r["size"], r["address"]))
        if args.json:
            print(json.dumps(rows, indent=1))
            return
        print(f"{len(rows)} functions matched only by generated asm. Rewrite these in C, largest first:\n")
        print(f"{'address':11} {'size':>7}  {'source':22} name")
        for r in rows[:args.count]:
            print(f"{r['address']:11} {r['size']:7}  {r['source']:22} {r['name']}")
        return

    unmatched = [(parse_addr(a), size) for a, size in index if parse_addr(a) not in matched]

    if args.address:
        addr = parse_addr(args.address)
        size = next((s for a, s in index if parse_addr(a) == addr), None)
        if size is None:
            sys.exit(f"{fmt_addr(addr)}: not a function start in {INDEX_JSON.name}")
        row = make_row(addr, size, names, class_headers)
        print(f"{fmt_addr(addr)}  {size} bytes  [{region_of(addr)}]")
        print(f"  matched: {addr in matched}")
        print(f"  name:    {names.get(addr, '(none in MW_REF_NAMES)')}")
        print(f"  header:  {row['header'] or '(none)'}")
        sys.exit(0)

    if args.beginner:
        unmatched.sort(key=lambda x: (x[1], x[0]))
    else:
        unmatched.sort(key=lambda x: -x[1])

    rows = []
    for addr, size in unmatched:
        if size < args.min_size:
            continue
        if args.max_size is not None and size > args.max_size:
            continue
        row = make_row(addr, size, names, class_headers)
        if args.has_header and not row["header"]:
            continue
        rows.append(row)
        if len(rows) >= args.count:
            break

    if args.json:
        print(json.dumps(rows, indent=1))
        return

    total = sum(1 for _ in unmatched)
    total_bytes = sum(s for _, s in unmatched)
    if args.beginner:
        print(f"{total} unmatched functions ({total_bytes} bytes). "
              f"Beginner targets (<= {args.max_size} bytes, named, header exists), smallest first:\n")
    else:
        print(f"{total} unmatched functions ({total_bytes} bytes). Top {len(rows)} by size:\n")
    print(f"{'address':11} {'size':>7}  {'region':22} {'header':28} name")
    for r in rows:
        print(f"{r['address']:11} {r['size']:7}  {r['region']:22} {r['header']:28} {r['name']}")


if __name__ == "__main__":
    main()
