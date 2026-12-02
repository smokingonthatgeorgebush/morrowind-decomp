#!/usr/bin/env python3
"""Run a full verified build against your Morrowind.exe and publish the
results to the `verified` git branch, where anyone can re-check them.

  python3 tools/publish_results.py                # full build, all units
  python3 tools/publish_results.py --only src/game/ -j 8
  python3 tools/publish_results.py --no-push      # dry run: build, but keep results local
  python3 tools/publish_results.py --force        # push even if the build failed

The verified branch only ever contains the results of the latest run; every
run is also kept permanently as a tag `verified-YYYY-MM-DDTHHMMSS`, so the full
audit trail survives branch updates. Each run records

  * the exact main-branch commit that was built,
  * the image fingerprint (version + code/data hashes),
  * the full build log (every function and its status),
  * the generated progress.json / results.json.

Anyone with a copy of the game can reproduce a run with two commands:

  git worktree add /tmp/mw-verify <main-commit>
  cd /tmp/mw-verify && python3 tools/publish_results.py

and diff their results against the branch.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.pe import PEImage  # noqa: E402
from mwtools.project import ImageRejected, ROOT, check_image, fingerprint, resolve_image_path  # noqa: E402

BRANCH = "verified"
FILES = ["site/data/progress.json", "site/data/history.json", "site/data/scoreboard.json",
         "build/results.json"]


def sh(args: list[str], **kw) -> subprocess.CompletedProcess:
    r = subprocess.run(args, cwd=ROOT, text=True, **kw)
    if kw.get("check") and r.returncode != 0:
        raise SystemExit(f"failed: {' '.join(args)}")
    return r


def git_is_clean() -> bool:
    # Tracked files only: untracked files are not part of the build unless
    # they are registered in build/units.json (which is tracked).
    return sh(["git", "status", "--porcelain", "--untracked-files=no"],
              capture_output=True).stdout.strip() == ""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--only", help="only units whose source path contains this text")
    ap.add_argument("--jobs", "-j", type=int, default=4)
    ap.add_argument("--no-push", action="store_true", help="build and write results, but do not push")
    ap.add_argument("--force", action="store_true", help="publish even when some functions did not match")
    ap.add_argument("--branch", default=BRANCH)
    args = ap.parse_args()

    image = resolve_image_path(args.image)
    img = PEImage(image)
    try:
        label = check_image(img)
    except ImageRejected as e:
        raise SystemExit(f"error: {e}")
    fp = fingerprint(img)
    print(f"image: {label}  ({image})")

    if not git_is_clean():
        raise SystemExit("error: working tree is dirty - commit or stash first")
    main_commit = sh(["git", "rev-parse", "HEAD"], capture_output=True, check=True).stdout.strip()

    # 1. Full build, results and log.
    cmd = [sys.executable, "tools/build_and_match.py", "--image", str(image),
           "--jobs", str(args.jobs), "--out", "build/results.json"]
    if args.only:
        cmd += ["--only", args.only]
    log_path = Path("build/results.log")
    t0 = time.time()
    with open(ROOT / log_path, "w") as log:
        print("$ " + " ".join(cmd), file=log, flush=True)
        r = subprocess.run(cmd, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT)
        print(f"\n(elapsed {time.time() - t0:.1f}s)", file=log)
    build_ok = r.returncode == 0
    log_path.chmod(0o644)
    print(f"build {'OK' if build_ok else 'FAILED (some functions did not match)'}"
          f" in {time.time() - t0:.1f}s; log: {log_path}")
    if not build_ok and not args.force:
        print("not publishing. Use --force to publish a run with mismatches"
              " (for example to record a regression), or fix the code first.")
        raise SystemExit(1)

    # 2. Progress data from this run.
    r = subprocess.run([sys.executable, "tools/progress.py", "--results", "build/results.json"],
                       cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stdout, r.stderr)
        raise SystemExit("progress.py failed")
    print(r.stdout.strip())

    # 3. Publish to the verified branch (new history per run).
    if args.no_push:
        print("--no-push: results written locally, not published")
        return

    results = json.loads((ROOT / "build/results.json").read_text())
    manifest = {
        "main_commit": main_commit,
        "main_commit_url": f"https://github.com/smokingonthatgeorgebush/morrowind-decomp/tree/{main_commit}",
        "generated": results["generated"],
        "image": results["image"],
        "fingerprint": fp,
        "functions": {s: sum(1 for f in results["functions"] if f["status"] == s)
                      for s in sorted({f["status"] for f in results["functions"]})},
        "matched_bytes": sum(f["size"] for f in results["functions"] if f["status"] == "match"),
        "all_match": build_ok,
    }

    wt = ROOT.parent / f".mw-verified-{int(time.time())}"
    sh(["git", "worktree", "add", "--detach", str(wt)], check=True)
    try:
        target = wt / "verified"
        target.mkdir()
        for f in [log_path, Path("build/results.json")] + [Path(p) for p in FILES]:
            (target / f.name).write_bytes((ROOT / f).read_bytes())
        (target / "manifest.json").write_text(json.dumps(manifest, indent=1) + "\n")
        subprocess.run(["git", "add", "-A"], cwd=wt, check=True)
        msg = (f"verified {results['generated']}: {manifest['functions']}"
               f" ({manifest['matched_bytes']} bytes) - main @ {main_commit[:12]}")
        subprocess.run(["git", "commit", "-q", "-m", msg], cwd=wt, check=True)
        subprocess.run(["git", "branch", "-f", args.branch, "HEAD"], cwd=wt, check=True)
        tag = "verified-" + results["generated"][:19].replace(":", "")  # unique per run
        subprocess.run(["git", "tag", "-f", tag, "HEAD"], cwd=wt, check=True)
        subprocess.run(["git", "push", "-f", "-q", "origin", args.branch, tag], cwd=wt, check=True)
        print(f"pushed branch '{args.branch}' and tag {tag}: {msg}")
    finally:
        sh(["git", "worktree", "remove", "--force", str(wt)])


if __name__ == "__main__":
    main()
