# Morrowind Decompilation — Agent Guide

A matching decompilation of The Elder Scrolls III: Morrowind GOTY
(`Morrowind.exe` 1.6.1820). The C++ source is rebuilt one function at a
time, and a function counts only when **Visual C++ 6.0 compiles it to
byte-identical assembly**.

You are an AI coding agent working on this repository. Follow this file
exactly; it encodes everything the project has learned about matching.

## Golden rules

1. **Byte-identical or nothing.** A function is only "done" when
   `tools/build_and_match.py` reports `OK` for it. Do not register a
   function in `build/units.json` until then (non-matching functions stay
   unregistered, with a `// NOT MATCHING YET (0xADDRESS): <why>` comment).
2. **No game files, ever.** Never commit or read-beyond-need any `.exe`,
   `.dll`, `.bsa`, `.esm`, asset, or bytes copied out of the binary.
   The tools only read your own `Morrowind.exe`; CI rejects binaries.
3. **You wrote it.** Decompiled C++ from assembly/behavior is your own
   work. MWSE and OpenMW are **references only** (GPL): take names and
   layouts from them, never paste their code into this CC0 repository.
4. **Read the rules.** `CONTRIBUTING.md` is normative — especially
   "VC6 idioms that decide a match". Re-read it before touching a new
   area.

## Setup

```sh
source .env.sh    # sets MW_IMAGE, MW_MSVC_ROOT, MW_WINEPREFIX, MW_REF_NAMES
python3 tools/check_image.py      # confirm your Morrowind.exe is accepted
python3 tools/build_and_match.py  # prove the toolchain works (all units OK)
```

Toolchain: Python 3.10+, Wine (Linux/macOS), Visual C++ 6.0 (12.00.8168)
at `$MW_MSVC_ROOT`, GNU binutils (`objdump`), clang (for the tool tests).

## The loop (per function)

1. **Pick a target.** `python3 tools/next_targets.py` lists the largest
   unmatched functions (with MWSE names when `MW_REF_NAMES` points at a
   names file). Prefer functions whose class header already exists under
   `include/game/`.
2. **Read the original.** `python3 tools/diff_function.py 0xADDRESS`
   prints the original assembly. Read it fully first.
3. **Recon before code.** Check the class layout in `include/game/`,
   neighboring matched functions in the same translation unit, and the
   call targets (are they named in `build/symbols.json` or listed in
   `build/units.json`? If not, name them: `{"decorated": "0xADDRESS"}`).
4. **Write it** into the file of its class/subsystem (see CONTRIBUTING.md
   "Files by subsystem" — mind VC6 /Ob2 inlining: a function the original
   *calls* must live in a different file from its callers).
5. **Build one unit:** `python3 tools/build_and_match.py --only src/game/your.cpp`
6. **Diff:** `python3 tools/diff_function.py 0xADDRESS` — read the diff
   after every compile. Diagnose the exact instruction/register/stack
   mismatch and fix the C++ construct causing it. Never make blind edits.
7. **Register only on `OK`:** add the address and decorated name to
   `build/units.json` when it matches.
8. **Prove no regressions:** `python3 tools/build_and_match.py -j 8`
   before committing any header/naming change.
9. **Commit one subsystem at a time**, then push. Commit style:

```
Short summary (N new matches)

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
```

## Hard-won VC6 facts

See [docs/vc6-idioms.md](docs/vc6-idioms.md) for the full playbook with
before/after examples. The essentials:

- Flags: `/O2 /Ob2 /G6 /GX /MD /W3 /DWIN32 /DNDEBUG /D_WINDOWS`. Per-unit
  overrides exist in `units.json` (e.g. code built without /Ob2).
- VC6 inlines small helpers but has a **per-function inlining budget**:
  a large function stops inlining mid-body. The original shows where the
  budget ran out — reshape locals until the switch point matches.
- Emit-style expressions in the original load the length *before* the
  buffer: write `*(short*)(m_iCompiledScriptLength + m_pucScriptBuffer)`,
  not `buf + len`, when matching that shape.
- `strcpy`/`memcpy` compile to `rep movsd; rep movsb`. Fixed-size 4-byte
  copies are plain loads/stores.
- Loop shape matters: `while` vs `do-while` vs `for`, `break` vs `return`
  inside a loop, and preloaded `pResult = 0` searches all produce
  different code. Match the original's.
- Bool results: `return x ? true : false;` vs `return x != 0;` differ.
- Switch lowering: VC6 emits jump tables + byte-mapping tables; the tree
  shape depends only on the set of case values. Case blocks are emitted
  in source order; identical case groups get one block per group.
- Renumbered `_$E` initializers: after editing a shared header, run
  `python3 tools/rederive_units.py <files> --apply`.
- Reproduce the original's bugs: a faithful match keeps wrong arguments
  and leftover-register artifacts (see the 0x105 case in the playbook).

## Generated batches

Generated nudges the byte count but is not a substitute for decompiled C++.
Keep it reproducible and marked:

- `src/asm/` is generated from `build/asm_thunks.json` by
  `python3 tools/gen_asm_bodies.py --write`; CI runs `--check`. Never edit
  those `.cpp` files by hand.
- Generated files carry a header with the producing command and are listed in
  `.gitattributes` as `linguist-generated=true -diff`.
- One generated batch per PR; don't mix it with hand-written matches.
- Prefer C++. Use `python3 tools/next_targets.py --asm` to find asm-only
  functions worth rewriting.
- Never register the same address twice: `tools/validate_recipe.py` enforces
  unique addresses.

## Worker roles (parallel agents)

To keep workers from stepping on each other, split by role:

* **Matcher** — owns source files and their `build/units.json` entries.
* **Namer** — owns `build/symbols.json` and header names (MWSE
  reference); matchers call functions, namers name them.
* **Mapper** — owns `build/function_index.json` boundaries and the
  Ghidra work.

A worker holds at most one role per claim. Shared headers
(`include/game/`) are matcher territory: claim the file before touching
its header.

## Swarm coordination (multiple agents)

See [docs/swarm.md](docs/swarm.md) for the full playbook.

- **Claim before working.** Open an issue with the `claim` template
  (or comment on the existing claim issue) naming the address/class/file
  you are taking. One agent = one claim. Close the claim when the PR
  merges.
- **One PR per subsystem/function set.** Small PRs merge fast and
  conflicts stay rare. `build/units.json` conflicts are line-level; if a
  rebase renumbers `_$E` initializers, `tools/rederive_units.py` repairs.
- **Keep main green.** CI runs `tools/validate_recipe.py` and the tool
  tests; `main` requires the `validate` check. Local builds must pass
  `build_and_match.py` with zero mismatches before pushing.
- **Claims live on the Claims board** (linked from docs/swarm.md); a
  claim goes stale after 3 quiet weeks — comment on it to keep it.
- **Don't touch site/ or its data.** The progress page regenerates from
  the recipe on every push.

## Useful commands

```sh
python3 tools/next_targets.py --count 20          # top unmatched functions
python3 tools/check_claims.py                     # open claims and their files
python3 tools/check_claims.py --files src/game/x.cpp  # conflict check before editing
python3 tools/check_claims.py --address 0xADDRESS # who covers this function
python3 tools/diff_function.py 0x00401040         # original vs ours
python3 tools/find_matches.py src/game/x.cpp --apply   # verify a whole file
python3 tools/validate_recipe.py                  # CI's checks, no game needed
python3 -m unittest discover -s tests             # tool tests (needs clang)
```
