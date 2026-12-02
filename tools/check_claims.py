#!/usr/bin/env python3
"""Cross-check work in progress against open claim issues.

Detects when a worker is about to touch a file (or header) that an open
claim issue already covers, and the other way round. Reads the claim
issues through the GitHub API (GITHUB_TOKEN env or `gh api`).

Examples:
  python3 tools/check_claims.py                       # all open claims
  python3 tools/check_claims.py --files include/game/script.h
  python3 tools/check_claims.py --diff                # files changed in the working tree
  python3 tools/check_claims.py --address 0x005028a0  # who covers this function
"""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import ROOT, UNITS_JSON, load_json, parse_addr  # noqa: E402

API = "https://api.github.com/repos/smokingonthatgeorgebush/morrowind-decomp"
TARGET = re.compile(r"### Target\s+(.+)", re.S)
ADDR = re.compile(r"0x[0-9a-fA-F]{8}")


def api(path: str) -> list[dict]:
    token = os.environ.get("GITHUB_TOKEN", "").strip()
    if token:
        req = urllib.request.Request(API + path, headers={
            "Authorization": f"bearer {token}",
            "Accept": "application/vnd.github+json"})
        with urllib.request.urlopen(req, timeout=30) as r:
            return json.load(r)
    # absolute path: `gh api` resolves relative paths against the local
    # checkout's repo context, which is wrong when run from a work tree
    out = subprocess.run(["gh", "api", API + path], capture_output=True, text=True, check=True)
    return json.loads(out.stdout)


def open_claims() -> list[dict]:
    issues = api("/issues?state=open&labels=claim&per_page=100")
    claims = []
    for i in issues:
        if "pull_request" in i:
            continue
        m = TARGET.search(i.get("body") or "")
        target = m.group(1).strip().splitlines()[0].strip() if m else ""
        claims.append({"number": i["number"], "title": i["title"],
                       "target": target, "url": i["html_url"]})
    return claims


def unit_for_address(addr: int) -> str | None:
    units = load_json(UNITS_JSON)
    for u in units["units"]:
        for f in u["functions"]:
            if parse_addr(f["address"]) == addr:
                return u["source"]
    return None


def files_for_claim(target: str) -> set[str]:
    """The source files a claim is likely to touch."""
    files: set[str] = set()
    t = target.strip()
    if t.startswith("src/") and (t.endswith(".cpp") or t.endswith(".c")):
        files.add(t)
        h = re.sub(r"\.cpp?$", ".h", t.replace("src/game/", "include/game/", 1))
        files.add(h)
    for m in ADDR.finditer(t):
        unit = unit_for_address(int(m.group(0), 16))
        if unit:
            files.add(unit)
    return files


def changed_files() -> list[str]:
    out = subprocess.run(["git", "diff", "--name-only"], cwd=ROOT,
                         capture_output=True, text=True).stdout
    return [l for l in out.splitlines() if l]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", nargs="+", help="files about to be worked on")
    ap.add_argument("--diff", action="store_true", help="use the working tree's changed files")
    ap.add_argument("--address", help="find the claim covering this function")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()

    claims = open_claims()

    if args.address:
        addr = parse_addr(args.address)
        unit = unit_for_address(addr)
        hits = [c for c in claims if args.address.lower() in c["target"].lower()
                or (unit and unit in files_for_claim(c["target"]))]
        if hits:
            for c in hits:
                print(f"#{c['number']} covers {args.address}: {c['title']} ({c['url']})")
        else:
            print(f"no open claim covers {args.address}; take it and open one")
        return

    files = args.files or (changed_files() if args.diff else [])
    if args.json:
        print(json.dumps([{**c, "files": sorted(files_for_claim(c["target"]))} for c in claims], indent=1))
        return

    if not files:
        if not claims:
            print("no open claims")
            return
        print(f"{len(claims)} open claim(s):")
        for c in claims:
            f = ", ".join(sorted(files_for_claim(c["target"]))) or "(no file mapping)"
            print(f"  #{c['number']:3} {c['target'] or c['title']:40s} files: {f}")
        return

    touched = set(files)
    print(f"checking {len(touched)} file(s) against {len(claims)} open claim(s):")
    conflicts = 0
    for c in claims:
        overlap = files_for_claim(c["target"]) & touched
        if overlap:
            conflicts += 1
            print(f"  CONFLICT #{c['number']} ({c['target'] or c['title']}): "
                  f"also touches {', '.join(sorted(overlap))}")
    # shared-header warning: any include/ file may be used by every unit
    headers = [f for f in touched if f.startswith("include/")]
    if headers:
        print(f"  NOTE: {', '.join(headers)} is a shared header; run the full build"
              " and tools/rederive_units.py after changing it")
    if not conflicts and not headers:
        print("  no conflicts")
    sys.exit(1 if conflicts else 0)


if __name__ == "__main__":
    main()
