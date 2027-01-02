# Setting up a workstation

Everything a contributor needs, in the order to set it up. Everything except Visual C++ 6.0 is free.

| What | Why | Where |
|---|---|---|
| Morrowind GOTY (your copy) | the target: `Morrowind.exe` 1.6.1820 | Steam, GOG, or disc patched to 1.6.1820 |
| Python 3.10+ | all project tools (standard library only) | your package manager |
| Wine | runs the compiler on Linux/macOS | your package manager |
| Visual C++ 6.0 | the only compiler that can match | your own media, see [toolchain.md](toolchain.md) |
| GNU binutils (`objdump`) | assembly in `diff_function.py` | your package manager |
| clang | only for the tool tests | your package manager |
| 7-Zip | only for `get_vc6.py` with disc images | your package manager |
| Ghidra 12.2+ with JDK 25+ | reading the code, naming, refining boundaries | [ghidra-sre.org](https://ghidra-sre.org/), [adoptium.net](https://adoptium.net/) |

## Local settings

Keep your paths in `.env.sh` at the repo root. It is git-ignored; start
from the committed example and edit the paths:

```sh
cp .env.sh.example .env.sh
```

`MW_IMAGE`, `MW_MSVC_ROOT`, `MW_MSVC_ROOT_VC6PP`, `MW_MSVC_ROOT_VC70`,
`MW_MSVC_ROOT_VC71`, `MW_WINEPREFIX` and `MW_REF_NAMES` mean the same as in that file:

```sh
export MW_IMAGE="$HOME/.local/share/Steam/steamapps/common/Morrowind/Morrowind.exe"
export MW_MSVC_ROOT="$HOME/vc6/VC98"
export MW_MSVC_ROOT_VC6PP="$HOME/vc6pp/VC98"  # NetImmerse units
export MW_MSVC_ROOT_VC70="$HOME/vc70"         # most linked libjpeg units
export MW_MSVC_ROOT_VC71="$HOME/vc71"         # zlib units
export MW_WINEPREFIX="$HOME/.wine-vc6"        # a dedicated prefix: WINEPREFIX=~/.wine-vc6 wineboot -i
export JAVA_HOME="/path/to/jdk-25"
export PATH="$JAVA_HOME/bin:/path/to/ghidra/support:$PATH"
# optional: {"0x00401000": "Name"} JSON shown by diff_function.py (keep it outside the repo)
export MW_REF_NAMES="$HOME/mw-refs/names.json"
```

Then `source .env.sh` in each new shell.

## Ghidra project

```sh
tools/ghidra_import.sh ../mw_decomp-work
```

This imports your `Morrowind.exe` into a Ghidra project in the work folder and runs full analysis. It also creates a function at every start in `build/function_index.json`, applies names from `MW_REF_NAMES` if set, and exports Ghidra's function list to `ghidra_functions.tsv`.
Open the project with `ghidraRun` (File > Open Project > `Morrowind.gpr`).

The project contains a copy of the game binary. **Keep the work folder outside the repository and never share it.**

## Reference material (optional, keep outside the repo)

* **MWSE** (github.com/MWSE/MWSE, GPL-2.0) names about 725 functions in this exact exe and many structure layouts. Use it as a reference only. Don't paste its code here, because this repository is CC0.
* **OpenMW** (github.com/OpenMW/openmw, GPL-3.0) is a behaviour and file-format reference. The same rule applies.
* **zlib 1.1.3** (zlib.net/fossils) and **libjpeg 6a** (ijg.org/files/jpegsrc.v6a.tar.gz) are the exact library versions linked into the exe. Their licenses allow reuse, so their sources can be the starting point for `src/zlib` and `src/libjpeg`.

## Check it all works

```sh
source .env.sh
python3 tools/check_image.py                 # OK: ...
python3 tools/diff_function.py 0x004e5770    # prints assembly
python3 -m unittest discover -s tests        # OK
python3 tools/get_vc6.py <media> ~/vc6       # once you have VC6: prints the compiler version
```

## Publish a verified build

CI cannot look at the original executable, so the only honest way to publish
match numbers is for someone with the game to run the full build against it:

```sh
python3 tools/build_and_match.py            # compile everything, compare, exit 0 if all match
python3 tools/publish_results.py            # the above + push results to the `verified` branch
```

`publish_results.py` refuses to publish a run with mismatches (use `--force`
to record a known regression). Each run publishes the full build log
(`build/results.log`, every function and its status), `results.json`, the
progress data, and a manifest recording the exact `main` commit that was
built and the image fingerprint. The branch keeps the latest run; every run
is kept permanently as a `verified-YYYY-MM-DD` tag. To re-check someone
else's run:

```sh
git worktree add /tmp/mw-verify <main-commit>   # the commit the run recorded
cd /tmp/mw-verify && source .env.sh
python3 tools/publish_results.py --no-push      # rebuild; diff build/results.log against the tag
```

