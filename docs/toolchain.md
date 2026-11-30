# Toolchain: Visual C++ 6.0

## Why VC6

`Morrowind.exe` 1.6.1820 was linked with linker version 6.0 and imports the VC6 runtime DLLs (`MSVCRT.dll`, `MSVCP60.dll`). Byte-identical output needs the same compiler.

The first class (`src/game/statistic.cpp`) matches with **VC6 12.00.8168** (the original release, no service pack) and the default flags. Small functions often compile the same under every service pack, so the exact service pack is **not confirmed yet**. Watch for functions that only match with a service pack applied.
The exe carries no Rich header, so the compiler build cannot be read from the file.

## Getting the compiler

Visual C++ 6.0 is proprietary and is **not distributed by this project**. Microsoft no longer sells it, and there is no free official download. Legitimate sources:

* your own Visual Studio 6.0 or Visual C++ 6.0 disc (Professional or Enterprise, any edition with the optimizing compiler, so **not** the Learning/Introductory edition),
* a used boxed copy with its license (check that the license allows transfer),
* a Visual Studio (MSDN) subscription, if its downloads still include it.

Please don't link to copies from abandonware or mirror sites in this project.

With the media in hand, one command extracts just the compiler, checks it under Wine, and reports its version:

```sh
python3 tools/get_vc6.py /path/to/VS6_disc1.iso ~/vc6       # or a mounted disc / installed folder
python3 tools/get_vc6.py --service-pack vs6sp5.exe ~/vc6    # optional: apply a service pack you have
export MW_MSVC_ROOT=~/vc6/VC98
```

It copies only `VC98/Bin`, `Include` and `Lib`, plus `MSPDB60.DLL` next to `CL.EXE`.
If your disc stores the files compressed, install with its `SETUP.EXE` under Wine (`WINEPREFIX=~/.wine-vc6 wine SETUP.EXE`) and run the tool on the installed folder.

## Running under Wine (Linux and macOS)

Any recent Wine works. CL.EXE is a console program and needs no Windows setup.

```sh
export MW_WINEPREFIX=$HOME/.wine-vc6     # optional: keep the compiler in its own prefix
wineserver -p                             # optional: keep Wine warm between compiles (much faster)
```

The tools call `wine CL.EXE /nologo /c <flags> /I include ...` and set `INCLUDE` to the VC98 headers.

## Compiler flags

The default flags are in `build/units.json` (`defaults.flags`), and each unit can override them (`flags`) or add to them (`extra_flags`).
The defaults are a hypothesis based on the binary:

| Flag | Evidence |
|---|---|
| `/MD` | imports MSVCRT.dll and MSVCP60.dll (shared runtime) |
| `/GX` | about 1,000 C++ exception-handling frames (`push -1; push <handler>; mov eax, fs:[0]`) |
| `/O2` | frame pointers are rare (only about 490 `push ebp; mov ebp, esp` in 3.2 MB) |
| no `/GR` | only 6 RTTI type descriptors in the whole exe (two game classes, `Attribute` and `Skill`, plus standard exceptions) |

Some code is built differently. The region around `0x00667000`-`0x0067a000` uses frame pointers and no 16-byte alignment, which suggests a library or C code compiled with other settings. The `TAKEOUT_` section is a separate code section of about 58 KB.
