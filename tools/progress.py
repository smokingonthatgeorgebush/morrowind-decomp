#!/usr/bin/env python3
"""Compute the numbers the website shows: progress, history and the scoreboard.

  python3 tools/progress.py --from-recipe          # CI / website: no game needed
  python3 tools/progress.py --results build/results.json   # from a local build_and_match run

--from-recipe counts every function listed in build/units.json as matched.
That holds because only verified functions are added to the recipe
(find_matches.py writes only matches; build_and_match.py must pass before a
pull request is merged).

Writes site/data/progress.json, site/data/history.json and
site/data/scoreboard.json. History and scoreboard come from git: the history
replays build/units.json commit by commit, and each function is credited to
the author of the commit that added its line (git blame), plus any
Co-Authored-By trailers in that commit. Only addresses, sizes and counts are
written, never code bytes.
"""
from __future__ import annotations

import argparse
import re
import json
import re
import subprocess
import sys
import time
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import (INDEX_JSON, ROOT, UNITS_JSON, in_third_party_region, load_json,  # noqa: E402
                             load_units, parse_addr, save_json)

DATA = ROOT / "site" / "data"
ADDR_LINE = re.compile(r'"address":\s*"(0x[0-9a-fA-F]+)"')
# Sources emitted by the repository's generators, not hand-decompiled C++.
GENERATED_SOURCES = {
    "src/game/small_templates.cpp",
    "src/game/ui_global_inits.cpp",
    "src/game/ni_register_loaders_00401340.cpp",
    "src/generated/const_returns.cpp",
    "src/generated/leaf_accessors.cpp",
    "src/generated/call_wrappers.cpp",
    "src/d3dx/small_templates.cpp",
    "src/d3dx/constructors_o1.cpp",
    "src/d3dx/scalar_dtors_o1.cpp",
    "src/d3dx/delay_stubs.cpp",
    "src/d3dx/folded_getters.cpp",
    "src/d3dx/folded_micro.cpp",
}
# Exact naked-asm bodies/thunks generated from the target instruction stream.
VENDOR_SOURCES = {
    "src/libjpeg/vendor/miint.c",
    "src/libjpeg/vendor/piint.c",
    "src/libjpeg/vendor/mcbcr.c",
}
ASM_SOURCES = {
    "src/asm/jump_thunks.cpp",
    "src/asm/jump_thunks2.cpp",
    "src/asm/tail_thunks.cpp",
    "src/asm/tail_thunks2.cpp",
    "src/d3dx/delay_stubs.cpp",
}
# Libraries whose source is public and is compiled into the executable.  Their
# functions are third-party code, never "game code hand-written".
THIRD_PARTY_PUBLIC = ("zlib", "libjpeg", "libpng")
PUBLIC_SOURCE_KIND = {
    "src/zlib/": "zlib",
    "src/libjpeg/": "libjpeg",
    "src/libpng/": "libpng",
}


def source_kind(address: int, src: str) -> str:
    """Classify one matched function by address first, source path second.

    Anything in a ``third_party_regions`` range from function_index.json is
    third-party code, whatever file it happens to live in.  Public-source
    libraries and vendor MMX keep their own categories; the remaining D3DX
    support code is reported separately.  Only code outside those regions and
    under ``src/game/`` is game code.
    """
    if src in VENDOR_SOURCES:
        return "vendor"
    for prefix, kind in PUBLIC_SOURCE_KIND.items():
        if src.startswith(prefix):
            return kind
    if in_third_party_region(address):
        return "d3dx-support"
    if src in ASM_SOURCES:
        return "asm-matched"
    if src in GENERATED_SOURCES or src.startswith("src/game/folded_") or src.startswith("src/d3dx/"):
        return "generated"
    if src.startswith("src/tu/"):
        return "initialisers"
    if src.startswith("src/ni/"):
        return "netimmerse"
    if src.startswith("src/game/"):
        return "hand-written"
    return "other"


NOREPLY = re.compile(r"^(?:(\d+)\+)?([A-Za-z0-9-]+)@users\.noreply\.github\.com$")
AUTHOR = re.compile(r"^(.*?)\s*<([^>]*)>$")
_LOGINS: dict[str, str | None] = {}
_MAILMAP: dict[tuple[str, str], tuple[str, str]] = {}


def current_login(uid: str) -> str | None:
    """The account's login today (accounts can be renamed; the numeric id never changes)."""
    if uid not in _LOGINS:
        import os
        import urllib.request
        req = urllib.request.Request(f"https://api.github.com/user/{uid}",
                                     headers={"Accept": "application/vnd.github+json", "User-Agent": "mw-decomp-progress"})
        token = os.environ.get("GITHUB_TOKEN") or os.environ.get("GH_TOKEN")
        if token:
            req.add_header("Authorization", f"Bearer {token}")
        try:
            with urllib.request.urlopen(req, timeout=10) as r:
                _LOGINS[uid] = json.loads(r.read()).get("login")
        except Exception:
            _LOGINS[uid] = None
    return _LOGINS[uid]


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def git_available() -> bool:
    try:
        git("rev-parse", "--git-dir")
        return True
    except (OSError, subprocess.CalledProcessError):
        return False


def person(name: str, email: str) -> dict:
    """Canonical identity from Git. .mailmap merges renamed accounts/addresses."""
    key = (name, email)
    if key not in _MAILMAP:
        try:
            out = git("check-mailmap", f"{name} <{email}>").strip()
            m = AUTHOR.match(out)
            _MAILMAP[key] = (m.group(1), m.group(2)) if m else key
        except Exception:
            _MAILMAP[key] = key
    name, email = _MAILMAP[key]
    m = NOREPLY.match(email or "")
    if not m:
        return {"name": name, "login": None, "avatar": None}
    uid, login = m.group(1), m.group(2)
    if uid:
        login = current_login(uid) or login
    avatar = (f"https://avatars.githubusercontent.com/u/{uid}?s=56" if uid
              else f"https://github.com/{login}.png?size=56")
    return {"name": login, "login": login, "avatar": avatar}


def scoreboard(index: dict[int, int], matched: set[int]) -> list[dict]:
    """Credit each matched function to the commit that added its units.json line."""
    if not git_available():
        return []
    try:
        blame = git("blame", "--line-porcelain", "--", str(UNITS_JSON.relative_to(ROOT)))
    except subprocess.CalledProcessError:
        return []
    commits: dict[str, dict] = {}
    credit: list[tuple[str, int]] = []
    sha = None
    for line in blame.splitlines():
        if re.match(r"^[0-9a-f]{40} ", line):
            sha = line.split()[0]
            commits.setdefault(sha, {})
        elif line.startswith("author "):
            commits[sha]["name"] = line[7:]
        elif line.startswith("author-mail "):
            commits[sha]["email"] = line[12:].strip("<>")
        elif line.startswith("\t"):
            m = ADDR_LINE.search(line)
            if m and sha and not sha.startswith("0000000"):
                a = parse_addr(m.group(1))
                if a in matched:
                    credit.append((sha, a))
    board: dict[str, dict] = {}
    trailers_cache: dict[str, list[str]] = {}
    for sha, a in credit:
        c = commits[sha]
        p = person(c.get("name", "?"), c.get("email", ""))
        e = board.setdefault(p["name"], {**p, "functions": 0, "bytes": 0, "with": defaultdict(int)})
        e["functions"] += 1
        e["bytes"] += index.get(a, 0)
        if sha not in trailers_cache:
            out = git("show", "-s", "--format=%(trailers:key=Co-Authored-By,valueonly,separator=%x1f)", sha).strip()
            trailers_cache[sha] = [t.strip() for t in out.split("\x1f") if t.strip()]
        for co in trailers_cache[sha]:
            cm = AUTHOR.match(co)
            cp = person(cm.group(1), cm.group(2)) if cm else person(co, "")
            if cp["name"] == p["name"]:       # self-credit (common in older commits)
                continue
            e["with"][cp["name"]] += index.get(a, 0)
    rows = sorted(board.values(), key=lambda e: (-e["bytes"], -e["functions"], e["name"]))
    for e in rows:
        e["with"] = [{"name": k, "bytes": v} for k, v in sorted(e["with"].items(), key=lambda kv: -kv[1])]
    return rows


def history_from_git(index: dict[int, int]) -> list[dict]:
    """Matched functions and bytes after every commit that changed the recipe (last per day)."""
    if not git_available():
        return []
    rel = str(UNITS_JSON.relative_to(ROOT))
    try:
        log = git("log", "--reverse", "--format=%H %cs", "--", rel)
    except subprocess.CalledProcessError:
        return []
    per_day: dict[str, dict] = {}
    for line in log.splitlines():
        sha, day = line.split()
        try:
            data = json.loads(git("show", f"{sha}:{rel}"))
        except (subprocess.CalledProcessError, json.JSONDecodeError):
            continue
        addrs = {parse_addr(f["address"]) for u in data.get("units", []) for f in u.get("functions", [])}
        addrs &= set(index)
        per_day[day] = {"date": day, "matched_functions": len(addrs),
                        "matched_bytes": sum(index[a] for a in addrs)}
    return list(per_day.values())


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    src = ap.add_mutually_exclusive_group()
    src.add_argument("--from-recipe", action="store_true", help="count every function in units.json as matched")
    src.add_argument("--results", help="JSON written by build_and_match.py --out")
    args = ap.parse_args()

    index_doc = load_json(INDEX_JSON)
    index = {parse_addr(a): n for a, n in index_doc["functions"]}
    sections = {name: (parse_addr(lo), parse_addr(hi)) for name, (lo, hi) in index_doc.get("sections", {}).items()}
    units = load_units()
    module_of = {f.address: u.module for u in units for f in u.functions}

    if args.results:
        matched = {parse_addr(f["address"]) for f in load_json(Path(args.results))["functions"]
                   if f["status"] == "match"} & set(index)
    else:
        matched = set(module_of) & set(index)

    def section_of(a: int) -> str:
        return next((n for n, (lo, hi) in sections.items() if lo <= a < hi), "?")

    by_section = defaultdict(lambda: {"functions": 0, "bytes": 0, "matched_functions": 0, "matched_bytes": 0})
    for a, n in index.items():
        s = by_section[section_of(a)]
        s["functions"] += 1
        s["bytes"] += n
        if a in matched:
            s["matched_functions"] += 1
            s["matched_bytes"] += n
    by_module = defaultdict(lambda: {"functions": 0, "bytes": 0})
    source_of = {f.address: u.source for u in units for f in u.functions}
    # Hand-written vs generated: the recipe's static initialisers (src/tu/)
    # are compiler-generated boilerplate, not decompiled game logic.
    by_kind = defaultdict(lambda: {"functions": 0, "bytes": 0})
    for a in matched:
        mod = module_of.get(a, "game")
        by_module[mod]["functions"] += 1
        by_module[mod]["bytes"] += index[a]
        kind = source_kind(a, source_of.get(a, ""))
        by_kind[kind]["functions"] += 1
        by_kind[kind]["bytes"] += index[a]

    # Work in progress: functions with a "// NOT MATCHING YET" comment
    wip_re = re.compile(r"// NOT MATCHING YET\s*\(?(0x[0-9a-fA-F]{8})\)?\s*:?\s*(.*)")
    wip = []
    for src_file in sorted((ROOT / "src").rglob("*.c*")):
        for m in wip_re.finditer(src_file.read_text(encoding="utf-8", errors="replace")):
            wip.append({"address": m.group(1), "file": src_file.relative_to(ROOT).as_posix(),
                        "note": m.group(2).strip()[:120]})

    now = time.gmtime()
    progress = {
        "generated": time.strftime("%Y-%m-%dT%H:%M:%SZ", now),
        "target": index_doc.get("target", "Morrowind.exe 1.6.1820"),
        "total": {"functions": len(index), "bytes": sum(index.values())},
        "matched": {"functions": len(matched), "bytes": sum(index[a] for a in matched)},
        "units": len(units),
        "by_section": [{"section": k, **v} for k, v in sorted(by_section.items())],
        "by_module": [{"module": k, **v} for k, v in sorted(by_module.items(), key=lambda kv: -kv[1]["bytes"])],
        "by_kind": [{"kind": k, **v} for k, v in sorted(by_kind.items(), key=lambda kv: -kv[1]["bytes"])],
        "wip": wip,
    }
    DATA.mkdir(parents=True, exist_ok=True)
    save_json(DATA / "progress.json", progress)
    history = history_from_git(index)
    if history:
        save_json(DATA / "history.json", history)
    board = scoreboard(index, matched)
    save_json(DATA / "scoreboard.json", board)

    t, m = progress["total"], progress["matched"]
    print(f"{m['functions']}/{t['functions']} functions, {m['bytes']}/{t['bytes']} bytes "
          f"({100 * m['bytes'] / max(1, t['bytes']):.3f}%); {len(history)} history points; "
          f"{len(board)} contributors")
    for e in board:
        print(f"  {e['name']}: {e['functions']} functions, {e['bytes']} bytes"
              + (f" (with {', '.join(w['name'] for w in e['with'])})" if e["with"] else ""))


if __name__ == "__main__":
    main()
