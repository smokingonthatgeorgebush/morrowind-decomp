# Toolchain: Visual C++ 6.0

## Why VC6

`Morrowind.exe` 1.6.1820 was linked with linker version 6.0 and imports the VC6 runtime DLLs (`MSVCRT.dll`, `MSVCP60.dll`). Byte-identical output needs the same compiler.

The exact **service pack is not confirmed yet**. SP5 is the likely candidate for a 2002 release, and matching the first class (see CONTRIBUTING.md) will settle it.
The exe carries no Rich header, so the compiler build cannot be read from the file.

## Getting the compiler

Visual C++ 6.0 is proprietary and is **not distributed by this project**. Use your own Visual Studio 6.0 (or Visual C++ 6.0) install media.
You need:

* the `VC98` folder (`Bin/CL.EXE`, `Bin/C1XX.DLL`, `Bin/C2.DLL`, `Include/`, `Lib/`)
* `MSPDB60.DLL`, normally in `Common/MSDev98/Bin` (the tools add that folder to the DLL path automatically)

Copying an installed `Microsoft Visual Studio` folder from a Windows machine or VM is the simplest route.

Point the tools at it:

```sh
export MW_MSVC_ROOT=/path/to/Microsoft\ Visual\ Studio   # or the VC98 folder itself
```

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
