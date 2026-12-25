# Morrowind Decompilation (TES3 decomp)

A **matching decompilation of The Elder Scrolls III: Morrowind**, Game of the Year Edition (`Morrowind.exe` version **1.6.1820**, with Tribunal and Bloodmoon).
The game's C++ source is rebuilt one function at a time, and a function counts only when **Visual C++ 6.0 compiles it to exactly the same bytes** as the original executable.

**Progress page and scoreboard:** https://smokingonthatgeorgebush.github.io/morrowind-decomp/

> This repository contains no game files, assets or executables, and never will.
> You need your own copy of Morrowind GOTY to check anything.

## Status

Early days, but moving fast. The compiler and flags are confirmed, the tooling is tested, and the executable has been mapped into source files:

<!-- status-table:start -->
| | |
|---|---|
| Target | `Morrowind.exe` 1.6.1820 (GOTY), x86, linked with Visual C++ 6.0 |
| Functions found | 31,118 (`build/function_index.json`: heuristic scan merged with Ghidra 12.2, cross-checked against MWSE) |
| Code in scope | 3,210,241 bytes |
| Source files found | 1,173 original `src/tu/` blocks; 1,888 units in the recipe |
| Game code hand-written | **2,714 functions, 563,263 bytes (17.55%)** — hand-decompiled game C++ in `src/game/` only, up to the 5,492-byte `UI_GetPaletteColour`; third-party libraries and NetImmerse are separate rows |
| Generated C++ wrappers | **1,144 functions, 19,759 bytes (0.62%)** — template-generated getters/setters/constructors from the repository generators |
| Asm-matched thunks/routines | **2,065 functions, 18,399 bytes (0.57%)** — exact naked-asm bodies for tiny wrappers and library/CRT thunks; byte-correct, but not high-level decompilation |
| Vendor MMX routines | **3 functions, 3,158 bytes (0.10%)** — Intel MMX code (Microsoft D3DX build), sourced via nanoFramework (MIT); not hand-written and not counted in the library row below |
| Third-party libraries (public source) | **248 functions, 54,260 bytes (1.69%)** — zlib 1.1.3, IJG libjpeg 6a and libpng 1.0.5 C, statically linked; detail rows below are included in this total |
| ↳ zlib 1.1.3 | **21 functions, 7,556 bytes (0.24%)** — all 21 linked functions matched with VC7.1 `/O2 /Os /G5`; 74 other source functions were link-eliminated (see [docs/zlib.md](docs/zlib.md)) |
| ↳ IJG libjpeg 6a (C) | **171 functions, 38,056 bytes (1.19%)** — linked C functions matched with VC7.0 except two VC6 adapters; Microsoft `jpglib6a` build (see [docs/libjpeg.md](docs/libjpeg.md)) |
| ↳ libpng 1.0.5 | **56 functions, 8,648 bytes (0.27%)** — linked read-side functions matched with VC7.0; Microsoft `pnglib` configuration (see [docs/libpng.md](docs/libpng.md)) |
| D3DX8 support code (generated/asm) | **124 functions, 2,699 bytes (0.08%)** — generated/asm helpers inside the statically linked D3DX8 region; not game code, not public-source code |
| Static initialisers | **17,232 functions, 379,148 bytes (11.81%)** — the original compiler-generated `NI_REGISTER_LOADER` / RTTI / `<iostream>` boilerplate in `src/tu/` |
| NetImmerse hand-written | **82 functions, 696 bytes (0.02%)** — engine code under `src/ni/`; not counted as game code |
| Matched in total | **23,612 functions, 1,041,382 bytes (32.4%)** in 1,888 source files |
<!-- status-table:end -->

The total is intentionally broken out: “hand-written” means reconstructed **game** C++ logic; third-party libraries, D3DX8 support code (generated/asm), NetImmerse, generated wrappers and asm-matched bodies are kept in separate rows so they do not inflate the game-code number. Classification is by address first: anything in the statically linked D3DX8 region is third-party whatever file it lives in. The top-level category rows add up exactly to “Matched in total”; the `↳` zlib, libjpeg and libpng rows are detail lines inside the third-party row, not extra bytes.

### Why the number went down from the early bulk pass

An earlier bulk pass reached roughly 24% by generating 6,000 naked-assembly bodies and counting them as matches. They assembled to the right bytes, but they were not decompiled C++ and could not be reviewed as code, so that batch was removed. Only the hand-written C++ row is reconstructed game logic; generated wrappers, exact asm thunks, D3DX8 support helpers and the original compiler initialisers are reported separately so the headline number is not inflated. The removed commits and the old `verified-*` tags are still in the history and still verify the commits they were built from.

### Can I trust these numbers?

GitHub Actions cannot look at the original executable, so the table above is the *recipe* side. Every so often a human with the game runs the full build against the real `Morrowind.exe` and publishes the result:

```sh
python3 tools/publish_results.py
```

This writes the complete build log (every function and its status) plus the results to the [`verified` branch](https://github.com/smokingonthatgeorgebush/morrowind-decomp/tree/verified/verified) and keeps each run forever as a [`verified-YYYY-MM-DD` tag](https://github.com/smokingonthatgeorgebush/morrowind-decomp/tags). Each entry records the exact `main` commit it built, the image fingerprint, and the per-function statuses — so you can re-run the same commit yourself and diff. The latest verified run is shown on the progress page.

## Quick start

You need Python 3.10+, your own **Morrowind GOTY** install, and **three proprietary compilers**: **Visual C++ 6.0** (the default for game code), **Visual C++ .NET 2002 (VC7.0)** (most linked libjpeg units), and **Visual C++ .NET 2003 (VC7.1)** (zlib). A VC6-only setup cannot rebuild the full recipe. All three are explained in [docs/toolchain.md](docs/toolchain.md).
On Linux and macOS the compilers run under Wine. `objdump` (GNU binutils) gives assembly diffs.
The full list (Wine, Ghidra, reference material, and a `.env.sh` for your paths) is in **[docs/setup.md](docs/setup.md)**.

```sh
export MW_IMAGE="$HOME/.local/share/Steam/steamapps/common/Morrowind/Morrowind.exe"
export MW_MSVC_ROOT=/path/to/VC98        # VC6, game code and libjpeg adapters; holds Bin/CL.EXE
export MW_MSVC_ROOT_VC70=/path/to/vc70   # VC7.0, most linked libjpeg; holds Bin/CL.EXE
export MW_MSVC_ROOT_VC71=/path/to/vc71   # VC7.1, zlib; holds bin/CL.EXE

python3 tools/check_image.py              # is this the right Morrowind.exe?
python3 tools/diff_function.py 0x00401040 # original assembly of a function
python3 tools/build_and_match.py          # compile every unit and compare
python3 -m unittest discover -s tests     # tool tests (needs clang)
```

## How it works

1. `build/function_index.json` lists every function in the executable by address and size, with no code.
2. You write C++ under `src/` and add the function's address and decorated name to `build/units.json`.
3. `tools/build_and_match.py` compiles each unit with the compiler recorded for it (VC6 by default; most libjpeg units use VC7.0 and zlib uses VC7.1) and compares every function with your `Morrowind.exe`:
   * every byte that is not an address must be identical,
   * every call and data reference must point at the same place: other functions through `build/units.json`, named data through `build/symbols.json`, and DLL imports through the exe's import table,
   * string literals and float constants must have identical contents at the address the original uses,
   * the function must be exactly as long as the original.
4. `tools/diff_function.py` shows the original and your build side by side until they match.
5. `tools/progress.py` turns results into the numbers on the progress page (the Pages workflow runs it on every push; its output is not committed).

The tools only **read** your executable. They never run it, patch it or unpack it. The Steam release wraps the exe in Steam's DRM stub (the `.bind` section), but its code sections are stored in plain form, so nothing needs to be removed.

See [CONTRIBUTING.md](CONTRIBUTING.md) for a worked example.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for the rules, the per-function loop
and the VC6 idioms. Work with an AI coding agent is welcome: `CLAUDE.md`
(and its twin `AGENTS.md`) at the repository root is the agent guide that
most tools read automatically, `tools/next_targets.py` picks the next
function to tackle, and claim issues coordinate parallel agents.

## Repository layout

```
CLAUDE.md, AGENTS.md        the guide for AI coding agents
build/units.json            the recipe: source files, compiler flags, functions they define
build/asm_thunks.json       manifest for the generated naked-asm thunk batches
build/asm_sources.json      approved vendor MMX sources (separate licences)
build/symbols.json          named data (vtables, globals) -> address
build/function_index.json   every function start and size (addresses only)
build/image_check.json      fingerprints of accepted Morrowind.exe copies
include/                    shared headers
src/                        decompiled source
src/asm/                    generated thunk bodies (regenerated by tools/gen_asm_bodies.py)
tools/                      build, compare, diff, scan and progress tools (Python, no dependencies)
tests/                      tool tests
site/                       the progress page (GitHub Pages)
docs/                       toolchain and target notes
```

## Roadmap

1. **Toolchain.** Get VC6 compiling under Wine and pin the service pack and default flags by matching the first class at `0x00401000`-`0x0040105a` (see CONTRIBUTING.md).
2. **Map the binary.** Refine function boundaries with Ghidra, then name classes from NetImmerse's own RTTI strings (130 `Ni*` class names are in the exe) and from existing community research.
3. **Libraries.** zlib 1.1.3 and libjpeg 6a (IJG) are linked in, and their exact source is public, so they are quick wins. NetImmerse 4.0 is a large, separate block.
4. **Game code.** Everything else, organised under the original source tree (`D:\Projects\TES3\Morrowind\...`, per paths left in the binary).

## Related projects

* [OpenMW](https://openmw.org/) is a from-scratch reimplementation of the engine and a great reference for behaviour and file formats. It is not a decompilation.
* [MWSE](https://github.com/MWSE/MWSE) (Morrowind Script Extender) has reverse-engineered many structures and function addresses for this exact executable. All 725 game functions it names line up with starts in `build/function_index.json`. It is GPL-2.0, so use it as a reference only and don't copy its code into this CC0 repository.
* The [UESP](https://en.uesp.net/wiki/Morrowind_Mod:Mod_File_Format) documents Morrowind's file formats.
* Inspired by the Fallout decompilations ([f3decomp.com](https://f3decomp.com/), fnvdecomp.com) and the N64/GameCube matching decomp community.

## Legal

This is a fan research and preservation project. It is not affiliated with or endorsed by Bethesda Softworks, ZeniMax Media or Microsoft.
The Elder Scrolls and Morrowind are trademarks of their respective owners.

* Contributors' own work is dedicated to the public domain under [CC0 1.0](LICENSE). That covers only what contributors wrote: not the game, its assets, or the libraries it links (NetImmerse, zlib, libjpeg, Bink), which keep their own terms.
* Files under `src/libjpeg/vendor/` are MIT-licensed (upstream notice kept), not CC0; see [src/libjpeg/vendor/README.md](src/libjpeg/vendor/README.md) and [LICENSE.TXT](src/libjpeg/vendor/LICENSE.TXT).
* Pull requests that contain any part of the game (executables, data files, assets, or code bytes copied from the binary) will be closed.
* The project does not provide or link to copy-protection circumvention tools.
* Rights holders can reach the maintainer through GitHub issues.

<!-- search terms: Morrowind decomp, Morrowind decompilation, TES3 decompilation, Elder Scrolls 3 decomp, Morrowind source code, Morrowind reverse engineering, Morrowind.exe, NetImmerse, Gamebryo, MSVC 6, Visual C++ 6.0, matching decompilation, game preservation -->
