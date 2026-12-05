# Toolchain: Visual C++ 6.0

## Why VC6

`Morrowind.exe` 1.6.1820 was linked with linker version 6.0 and imports the VC6 runtime DLLs (`MSVCRT.dll`, `MSVCP60.dll`). Byte-identical output needs the same compiler.

The game code matches with **VC6 12.00.8168** (the original release, no service pack) and **`/O2 /Ob2 /G6 /GX /MD`**: `/Ob2` (inline any suitable function) and `/G6` (Pentium Pro scheduling) were confirmed by the Statistic class, where both change the generated code. Third-party libraries were built differently: most linked libjpeg units match **Visual C++ .NET 2002 (VC7.0, 13.00.9466)**, zlib 1.1.3 matches **Visual C++ .NET 2003 (VC7.1, 13.10.3077)** exactly (see [zlib.md](zlib.md) and [libjpeg.md](libjpeg.md)).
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
| `/O2` | frame pointers are rare (only about 490 `push ebp; mov ebp, esp` in 3.2 MB); confirmed by matches |
| `/Ob2` | `ModBaseWithCaps` is inlined into `ModSkillCapped` although not declared inline; the `<iostream>` initializers have the `/Ob2` shape |
| `/G6` | `ModCurrentWithCaps` only matches with Pentium Pro scheduling |
| `/GX` | about 1,000 C++ exception-handling frames (`push -1; push <handler>; mov eax, fs:[0]`) |
| `/MD` | imports MSVCRT.dll and MSVCP60.dll (shared runtime) |
| no `/GR` | only 6 RTTI type descriptors in the whole exe (two game classes, `Attribute` and `Skill`, plus standard exceptions) |

Some library code (79 source files around `0x00694000`-`0x006a2000` so far) was built **without `/Ob2`**: VC6 then emits each static object's initialiser as four separate functions. Those units carry their own `flags` in `build/units.json`.

Library code is built differently. zlib 1.1.3 lives around
`0x00679000`-`0x00694000` without 16-byte alignment. Its objects were
compiled with **Visual C++ .NET 2003 (VC7.1, compiler 13.10.3077)**. The
linked libjpeg 6a decoder objects mostly match **VC7.0 (13.00.9466)** with
`/O2 /Os /G6 /GX /MT`; two small adapter units need VC6.
VC6 release, VC6 SP5, the VC6 Processor Pack, Watcom 10/11 and Borland C++
5.5 were tried and all fail for zlib, most visibly on the 901-byte
`huft_build`, which uses a calling convention VC6 never emits. See
[zlib.md](zlib.md) and [libjpeg.md](libjpeg.md) for the per-file flags.

## Visual C++ .NET 2002 for libjpeg

Most libjpeg units carry `"compiler": "vc70"` in `build/units.json` and use
flags `/O2 /Os /G6 /GX /MT`. Point the tools at the compiler with:

```sh
export MW_MSVC_ROOT_VC70="$HOME/vc70"   # folder containing Bin/CL.EXE
```

VC7.0's `/Os` optimizer preserves the original's `and BYTE PTR [mem],0`
stores; VC7.1 rewrites them as `mov BYTE PTR [mem],0`, which leaves many
otherwise-identical functions two bytes short or long. A licensed Visual
C++ .NET 2002 install is proprietary and is not distributed here.

## Visual C++ .NET 2003 for zlib

The zlib units carry `"compiler": "vc71"` in `build/units.json`. The tools
read its location from a second environment variable, so VC6 stays the
default for everything else:

```sh
export MW_MSVC_ROOT_VC71="$HOME/vc71"       # folder containing bin/CL.EXE
# Under Wine, either install both toolchains in one prefix, or:
export MW_WINEPREFIX_VC71="$HOME/.wine-vc71"
```

A licensed Visual C++ .NET 2003 install or the Microsoft Visual C++ Toolkit
2003 provides this compiler. The toolkit is a free Microsoft release, but
it is no longer distributed by Microsoft; use media you already have.
`tools/build_and_match.py --only src/zlib` then selects VC7.1 automatically
for those units and VC6 for the rest.

The `TAKEOUT_` section is a separate code section of about 58 KB.
