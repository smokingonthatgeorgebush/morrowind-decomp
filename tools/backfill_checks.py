#!/usr/bin/env python3
"""Backfill the `validate` check run for historical commits.

Runs in the backfill workflow, which grants checks:write. For every SHA in
INPUT_SHAS it checks out that tree, runs the same checks as validate.yml
(validate_recipe.py and the tool tests), and only on success records a
completed `validate` check run on that commit. Commits that genuinely fail
validation are reported and left alone.
"""
from __future__ import annotations

import json
import os
import subprocess
import urllib.error
import urllib.request

API = "https://api.github.com"


def api(method: str, path: str, data: dict | None = None) -> dict:
    body = json.dumps(data).encode() if data is not None else None
    req = urllib.request.Request(
        f"{API}{path}", method=method, data=body,
        headers={"Authorization": f"Bearer {os.environ['GITHUB_TOKEN']}",
                 "Accept": "application/vnd.github+json",
                 "User-Agent": "morrowind-decomp-backfill"})
    with urllib.request.urlopen(req) as r:
        return json.load(r)


def main() -> None:
    repo = os.environ["GITHUB_REPOSITORY"]
    shas = os.environ.get("INPUT_SHAS", "").split()
    print(f"backfilling {len(shas)} commits")
    for sha in shas:
        runs = api("GET", f"/repos/{repo}/commits/{sha}/check-runs")["check_runs"]
        if any(r["name"] == "validate" and r.get("conclusion") == "success" for r in runs):
            print(sha, "already green")
            continue
        wt = f"/tmp/backfill-{sha[:10]}"
        subprocess.run(["git", "worktree", "add", "--detach", wt, sha], check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)
        ok, log = True, ""
        for cmd in (["python3", "tools/validate_recipe.py"],
                    ["python3", "-m", "unittest", "discover", "-s", "tests"]):
            r = subprocess.run(cmd, cwd=wt, capture_output=True, text=True)
            log += r.stdout[-1500:] + r.stderr[-1500:]
            if r.returncode != 0:
                ok = False
                break
        subprocess.run(["git", "worktree", "remove", "--force", wt], check=True)
        if ok:
            api("POST", f"/repos/{repo}/check-runs", {
                "name": "validate", "head_sha": sha, "status": "completed",
                "conclusion": "success",
                "output": {"title": "validate (backfilled)",
                           "summary": "tools/validate_recipe.py and the tool tests "
                                      "pass on this commit's tree."}})
            print(sha, "GREEN")
        else:
            print(sha, "FAILED")
            print(log[-600:])


if __name__ == "__main__":
    main()
