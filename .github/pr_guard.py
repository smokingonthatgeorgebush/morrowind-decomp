#!/usr/bin/env python3
"""PR guard: warn when a pull request touches shared state (include/ headers,
build/units.json, build/symbols.json), cross-check open claim issues for
conflicts, and warn when addresses newly added to build/units.json do not
have their build_and_match.py `OK` line pasted in the PR body. Posts one
comment per PR and keeps it updated."""
import json
import os
import re
import sys
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from check_claims import api, files_for_claim, open_claims  # noqa: E402

REPO = "smokingonthatgeorgebush/morrowind-decomp"
SHARED_PATHS = ("include/", "build/units.json", "build/symbols.json")
ADDRESS_LINE = re.compile(r'"address"\s*:\s*"(0x[0-9a-fA-F]+)"')
OK_LINE = re.compile(r"\bOK\s+(0x[0-9a-fA-F]+)\b")


def added_unit_addresses(files: list[dict]) -> tuple[set[int], bool]:
    """Addresses added to build/units.json in this PR, and whether the patch
    was available (GitHub omits patches for very large diffs)."""
    added: set[int] = set()
    patch_seen = False
    for f in files:
        if f.get("filename") != "build/units.json":
            continue
        patch = f.get("patch")
        if patch is None:
            continue
        patch_seen = True
        for line in patch.splitlines():
            if line.startswith("+") and not line.startswith("+++"):
                m = ADDRESS_LINE.search(line)
                if m:
                    added.add(int(m.group(1), 16))
    return added, patch_seen


def ok_addresses(body: str) -> set[int]:
    return {int(m.group(1), 16) for m in OK_LINE.finditer(body or "")}


def main() -> None:
    pr = int(os.environ["PR_NUMBER"])
    file_objects = api(f"/pulls/{pr}/files?per_page=100")
    files = [f["filename"] for f in file_objects]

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
    if "build/units.json" in shared:
        added, patch_seen = added_unit_addresses(file_objects)
        if added:
            pull = api(f"/pulls/{pr}")
            missing = sorted(added - ok_addresses(pull.get("body", "")))
            shown = ", ".join(f"0x{a:08x}" for a in missing[:12])
            if len(missing) > 12:
                shown += f", ... ({len(missing)} total)"
            if missing:
                lines.append("")
                lines.append(":warning: **Newly registered addresses without an `OK` line in the PR body:** "
                             + shown)
                lines.append("- Paste the `OK` line from `build_and_match.py`, or do not register the "
                             "address. If verification cannot run, keep the code unregistered and mark "
                             "the PR `unverified` (see `CLAUDE.md`).")
            else:
                lines.append(f"- All {len(added)} newly registered address(es) have `OK` lines in the PR body.")
        elif not patch_seen:
            lines.append("- Could not read the `build/units.json` patch; verify the pasted `OK` lines manually.")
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
