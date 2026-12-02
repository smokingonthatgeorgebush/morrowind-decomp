#!/usr/bin/env python3
"""PR guard: warn when a pull request touches shared state (include/ headers,
build/units.json, build/symbols.json) and cross-check open claim issues
for conflicts. Posts one comment per PR and keeps it updated."""
import json
import os
import sys
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from check_claims import api, files_for_claim, open_claims  # noqa: E402

REPO = "smokingonthatgeorgebush/morrowind-decomp"
SHARED_PATHS = ("include/", "build/units.json", "build/symbols.json")


def main() -> None:
    pr = int(os.environ["PR_NUMBER"])
    files = [f["filename"] for f in api(f"/pulls/{pr}/files?per_page=100")]

    shared = [f for f in files if f.startswith(SHARED_PATHS)]
    if not shared:
        print("no shared files touched; nothing to add")
        return

    claims = open_claims()
    conflicts = []
    touched = set(files)
    for c in claims:
        overlap = files_for_claim(c["target"]) & touched
        if overlap:
            conflicts.append((c, sorted(overlap)))

    lines = [":warning: **Shared state touched** — verify before merging:\n"]
    lines.append("```")
    for f in shared:
        lines.append(f)
    lines.append("```")
    lines.append("- Run `python3 tools/build_and_match.py -j 8` locally: zero mismatches.")
    if any(f.startswith("include/") for f in shared):
        lines.append("- Header changes can renumber `_$E` initialisers: run "
                    "`python3 tools/rederive_units.py <files> --apply`.")
    if any(f.startswith("build/") for f in shared):
        lines.append("- Recipe changes must keep `tools/validate_recipe.py` clean.")
    if conflicts:
        lines.append("\n**Open claims overlapping this PR:**")
        for c, overlap in conflicts:
            lines.append(f"- #{c['number']} ({c['target'] or c['title']}) also touches "
                         f"{', '.join(overlap)}")
    lines.append("\n*(automated by .github/pr_guard.py)*")

    body = "\n".join(lines)

    # update or create the guard comment
    token = os.environ["GITHUB_TOKEN"]
    req = urllib.request.Request(
        f"https://api.github.com/repos/{REPO}/issues/{pr}/comments?per_page=100",
        headers={"Authorization": f"bearer {token}",
                 "Accept": "application/vnd.github+json"})
    with urllib.request.urlopen(req, timeout=30) as r:
        comments = json.load(r)
    bot = next((c for c in comments if c["body"].startswith(":warning: **Shared state touched**")), None)

    if bot:
        req = urllib.request.Request(
            f"https://api.github.com/repos/{REPO}/issues/comments/{bot['id']}",
            data=json.dumps({"body": body}).encode(),
            headers={"Authorization": f"bearer {token}",
                     "Accept": "application/vnd.github+json"}, method="PATCH")
    else:
        req = urllib.request.Request(
            f"https://api.github.com/repos/{REPO}/issues/{pr}/comments",
            data=json.dumps({"body": body}).encode(),
            headers={"Authorization": f"bearer {token}",
                     "Accept": "application/vnd.github+json"})
    with urllib.request.urlopen(req, timeout=30) as r:
        print("comment posted/updated:", r.status)


if __name__ == "__main__":
    main()
