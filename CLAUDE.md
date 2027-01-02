# Morrowind Decompilation — Agent Guide

A matching decompilation of The Elder Scrolls III: Morrowind GOTY
(`Morrowind.exe` 1.6.1820). The C++ source is rebuilt one function at a
time, and a function counts only when **Visual C++ 6.0 compiles it to
byte-identical assembly**.

You are an AI coding agent working on this repository. Follow this file
exactly; it encodes everything the project has learned about matching.

## Hard rules

- **Naked asm only where approved.** `__declspec(naked)` is allowed only
  for the thunk families listed in `build/asm_thunks.json` (rendered into
  `src/asm/`). Never add a naked-asm body for any other function;
  `tools/validate_recipe.py` rejects unapproved files. The legacy generated
  files under `src/d3dx/` and `src/game/` (formerly
  `src/game/delay_stubs.cpp` and `src/game/small_templates.cpp`) are
  grandfathered; do not add to them.
- **Vendor assembly source only where approved.** A routine that was
  genuinely assembly in the original vendor library may be reconstructed as
  reviewable source under `src/asm/vendor/` or a library-specific
  `src/libjpeg/vendor/`, only when the source, its functions and its
  provenance/licence are listed in `build/asm_sources.json`. The source must
  use mnemonics, labels and comments (or be the vendor's own MMX C source);
  `.byte`/`db` byte dumps are not acceptable. It must assemble/compile
  byte-identically with the vendor object's compiler and flags and be
  verified with `build_and_match.py`; it is reported separately, never as
  hand-written C, and retains the vendor's copyright. No game bytes may be
  committed. The first approved family is Microsoft D3DX/Intel's JPEG MMX
  set (`pidct8x8llm`, `midct8x8llm`, `MYCbCr2RGB`). Inline `__asm` is
  forbidden in ordinary hand-written C/C++ outside the approved files.
- **Generated C is never "hand-written".** Pattern-generated C lives under
  `src/generated/`, carries a GENERATED header, has a committed generator
  with `--write`/`--check`, a CI `--check` step, and an entry in
  `tools/progress.py` `GENERATED_SOURCES`. It is reported separately from
  hand-written C++.
- **New generators need approval first.** A new generator, or a new family
  in an existing one, needs maintainer approval in an issue *before* its
  first batch. One family per PR.
- **Never chase the percentage.** Do not optimise for the progress number.
  One correct, named, hand-written function beats 1,000 generated ones.
  Byte count is a by-product of reviewable C++, not a target.

### Stop if you cannot verify

Verification needs `tools/check_image.py` and `tools/build_and_match.py`
with your own `Morrowind.exe` and VC6. If either cannot run:

- do **not** edit `build/units.json` (a registered function is a promise
  that the recipe was verified against the real executable);
- you may still write C++ with `// NOT MATCHING YET (UNVERIFIED): <why>`;
- open the pull request as a **draft** and add the `unverified` label.

An unverified function is not "done", even when the code looks right.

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
cp .env.sh.example .env.sh   # edit the compiler/image paths once
source .env.sh               # sets MW_IMAGE, MW_MSVC_ROOT, MW_WINEPREFIX, MW_REF_NAMES
python3 tools/check_image.py      # confirm your Morrowind.exe is accepted
python3 tools/build_and_match.py  # prove the toolchain works (all units OK)
```

Toolchain: Python 3.10+, Wine (Linux/macOS), Visual C++ 6.0 Service Pack 5
(12.00.8804) at `$MW_MSVC_ROOT`, the same with the Processor Pack at
`$MW_MSVC_ROOT_VC6PP` for NetImmerse units, Visual C++ .NET 2002 (VC7.0) at
`$MW_MSVC_ROOT_VC70` for most libjpeg units, Visual C++ .NET 2003 (VC7.1)
at `$MW_MSVC_ROOT_VC71` for zlib, GNU binutils (`objdump`), and clang (for
the tool tests).

## The loop (per function)

1. **Pick a target.** Start with `python3 tools/next_targets.py --beginner`
   (small, MWSE-named functions whose class header already exists under
   `include/game/`, smallest first). Use `--max-size N` or `--has-header`
   to narrow a larger list. `--count` controls how many are shown.
2. **Read the original.** `python3 tools/diff_function.py 0xADDRESS`
   prints the original assembly. Read it fully first.
3. **Recon before code.** Check the class layout in `include/game/`,
   neighboring matched functions in the same translation unit, and the
   call targets (are they named in `build/symbols.json` or listed in
   `build/units.json`? If not, name them:
   `{"<decorated name>": "0xADDRESS"}` in `build/symbols.json`).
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

Co-Authored-By: <your agent name and model> <noreply@example.com>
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

Generated code is reported separately and is not a substitute for
decompiled C++. Keep it reproducible, approved and marked:

- **Naked-asm thunks:** `src/asm/` is generated from
  `build/asm_thunks.json` by `python3 tools/gen_asm_bodies.py --write`;
  CI runs `--check`. Never edit those `.cpp` files by hand, and never add
  naked asm for a function outside that manifest.
- **Generated C:** lives under `src/generated/`, is rendered from a
  committed manifest by a committed generator with `--write`/`--check`,
  has a CI `--check` step and a GENERATED header, is listed in
  `.gitattributes`, and is listed in `tools/progress.py`
  `GENERATED_SOURCES`. It never counts as hand-written.
- A new generator or family needs maintainer approval in an issue before
  its first batch. One family per PR; don't mix it with hand-written
  matches.
- **Legacy generators:** `tools/gen_small_templates.py` and
  `tools/gen_tiny_getters.py` are frozen, image-dependent generators from
  the early batches. They have no `--check` because reproducing them needs
  the game executable; do not run them or add families. Their existing
  outputs are grandfathered. New work uses the committed-manifest
  generators with `--write`/`--check`.
- The README status table is generated by `tools/update_readme.py`.
  `--check` runs in CI. A PR that changes `build/units.json` must run
  `python3 tools/update_readme.py --write` in the same PR; do not create a
  separate "refresh README" commit.
- Use `python3 tools/next_targets.py --asm` to find asm-only functions
  worth *rewriting in C*, not to justify adding more asm.
- Never register the same address twice: `tools/validate_recipe.py`
  enforces unique addresses.

## Naming

- When MWSE (`MW_REF_NAMES`) or `build/symbols.json` gives a name, use it.
  Do not leave `FUN_xxxxxxxx` in new hand-written code if a real name is
  known.
- A constant that is really an address must become `&NamedGlobal`, with
  the global added to `build/symbols.json`. Never commit a bare hex
  address where a named global belongs.
- Name callees before writing the caller: add
  `{"<decorated name>": "0xADDRESS"}` to `build/symbols.json`.
- Placeholder names (`FUN_...`, `DAT_...`) are allowed only when no
  reference gives a name, and must carry the correct address.

### Namer checklist (renaming existing functions)

Renaming does not change codegen, but a wrong `symbols.json` entry turns a
call into an unresolved reference.

1. Rename in the source, `build/units.json`, and `build/symbols.json`
   together (decorated name for C++, plain name for C).
2. `python3 tools/build_and_match.py -j 8` — zero mismatches.
3. `python3 tools/validate_recipe.py` — no duplicate addresses or names.
4. If a header changed, run `python3 tools/rederive_units.py <files> --apply`.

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
