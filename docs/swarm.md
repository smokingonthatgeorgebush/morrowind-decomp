# Running an AI swarm on morrowind-decomp

This project is deliberately swarm-friendly: every function is an
independent unit of work, verification is a single command, and the only
shared state is the recipe (`build/units.json`, `build/symbols.json`).
This page describes how to run several AI workers in parallel safely.

## What one worker does

See `CLAUDE.md` at the repository root for the per-function loop. In
short: pick a target, read the original assembly, write C++ in the
function's subsystem file, and iterate with `build_and_match.py` until
the function reports `OK`. A worker's output is one small pull request.

## The Claims board

Every claim issue lands on the
[Claims project board](https://github.com/users/smokingonthatgeorgebush/projects/1)
with **Claim type** (function / class / file / batch) and **Region**
(game code / zlib / library / CRT / TAKEOUT_) fields filled in
automatically, so an orchestrator can see the whole run at a glance and
route new workers to free regions. The board's Status column follows the
issue's open/closed state; merged claims show as Done.

Board automation comes from `.github/workflows/claims.yml` and
`.github/claims_board.py`. To enable the field-filling part, create one
repository secret:

1. GitHub -> Settings -> Developer settings -> Fine-grained personal
   access tokens -> Generate new token:
   * Repository access: **Only select repositories** -> `morrowind-decomp`
   * Permissions -> Repository permissions -> **Projects: Read and write**
2. Copy the token, then in the repository: Settings -> Secrets and
   variables -> Actions -> New repository secret:
   * Name: `CLAIMS_TOKEN`, Value: the token.

Without the secret the workflow exits quietly; enable the board's
built-in workflow instead (board -> Workflows -> Auto-add to project ->
filter `label:"claim"`), which adds the issues but not the fields.

## Coordination rules

1. **One worker = one claim.** Before starting, a worker opens a claim
   issue (template "Claim a function / class / file", label `claim`)
   naming its target. Never work a function that someone else claimed.
   Close the claim when the PR merges. A claim with no activity for 3
   weeks is flagged `stale-claim` and closed after 2 more
   (`.github/workflows/stale-claims.yml`); workers keep a long-running
   claim alive by commenting on it.

   An agent without GitHub issue access cannot open the claim itself: ask
   the human operator to open it and wait for the issue number before
   starting. Do not begin work on an unclaimed target.
2. **Batch runs.** An orchestrator tracking several workers opens a
   "Swarm run" issue and links every worker claim back to it.
3. **Targets never overlap.** Two functions in the same file can be
   claimed by two workers *only* if the claims list the exact addresses
   and both workers agree to keep their edits to disjoint regions of the
   file. Safer: one claim per source file unless the functions are in
   different files.
4. **Small PRs, one subsystem each.** The recipe files are the only
   conflict-prone state and their conflicts are line-level: rebasing
   usually merges cleanly. After editing a shared header, run
   `python3 tools/rederive_units.py <files> --apply` to absorb `_$E`
   renumbering before committing.
5. **Never commit unverified work to `build/units.json`.** A function is
   registered only when it reports `OK`. If verification cannot run, WIP
   lives in the source file with a `// NOT MATCHING YET (UNVERIFIED)`
   comment, the PR is a draft, and it carries the `unverified` label.
6. **Main stays green.** CI runs `tools/validate_recipe.py` and the tool
   tests on every push and PR. Workers run them locally before pushing.

## Picking targets

```
python3 tools/next_targets.py --beginner
```

starts with small, MWSE-named functions whose class header already exists
under `include/game/`, smallest first. `--count`, `--min-size`,
`--max-size` and `--has-header` refine the list; `--json` is available for
orchestrators. Without `MW_REF_NAMES`, start from
`python3 tools/next_targets.py --count 50` and read
`python3 tools/next_targets.py 0xADDRESS` for one target. Library regions
(zlib, NetImmerse, TAKEOUT_) are a different league: check
`docs/toolchain.md` for their build flags before touching them.

## Merging

Maintainer merges PRs in any order; conflicts in the recipe are line
additions. If two workers edited the same file, the later PR rebases and
reruns `build_and_match.py` for the whole file. The progress page and
scoreboard regenerate from the recipe on every push to `main`, so a
worker's merged functions appear there automatically.

## Tooling the workers share

| Tool | What it gives a worker |
|---|---|
| `tools/next_targets.py` | ranked list of unmatched functions |
| `tools/diff_function.py` | original assembly of one function |
| `tools/build_and_match.py` | compile one unit or everything, compare byte-for-byte |
| `tools/find_matches.py --apply` | find and register every match in a file |
| `tools/check_claims.py` | claim conflicts and shared-header warnings before editing |
| `tools/validate_recipe.py` | the CI checks, runnable without the game |
| `tools/rederive_units.py --apply` | repair unit lists after header changes |

The `pr-guard` workflow warns on pull requests that touch shared state
(`include/` headers, `build/units.json`, `build/symbols.json`) and lists
open claims that overlap the PR's files.

Everything except the compiler and the game is in this repository, so a
worker needs nothing else to start.
