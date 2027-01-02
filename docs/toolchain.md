# Toolchain: Visual C++ 6.0, Service Pack 5

## Why VC6

`Morrowind.exe` 1.6.1820 was linked with linker version 6.0 and imports the VC6 runtime DLLs (`MSVCRT.dll`, `MSVCP60.dll`). Byte-identical output needs the same compiler.

The game code matches with **VC6 Service Pack 5** (`CL.EXE` 12.00.8804, `C2.DLL` 12.0.8966) and **`/O2 /Ob2 /G6 /GX /MD`**: `/Ob2` (inline any suitable function) and `/G6` (Pentium Pro scheduling) were confirmed by the Statistic class, where both change the generated code. Third-party libraries were built differently: most linked libjpeg units match **Visual C++ .NET 2002 (VC7.0, 13.00.9466)**, zlib 1.1.3 matches **Visual C++ .NET 2003 (VC7.1, 13.10.3077)** exactly (see [zlib.md](zlib.md) and [libjpeg.md](libjpeg.md)).
NetImmerse was built with Service Pack 5 plus the **Visual C++ 6.0 Processor Pack** (`C2.DLL` 13.00.9044), without `/G6` (see [below](#the-processor-pack-for-netimmerse)).

### The Rich header

Disc copies of `Morrowind.exe` carry a Rich header, which counts the objects each compiler built. None was found in the Steam copy, which is wrapped in Steam's DRM stub. The main C++ compilers in the disc versions:

| Stamp | Compiler | Game 1.2 / 1.3 / 1.6 | Construction Set 1.2 / 1.3 / 1.6 |
|---|---|---|---|
| `0x0b` / 8966 | VC6 Service Pack 5 | 204 / 206 / 206 | 67 / 68 / 68 |
| `0x31` / 9044 | VC6 Service Pack 5 + Processor Pack | 225 / 225 / 225 | 223 / 223 / 223 |
| `0x1d` / 9178 | earlier VC7 build | 67 / 67 / 67 | 0 / 0 / 0 |
| `0x1d` / 9466 | VC7.0 | 0 / 0 / 0 | 0 / 0 / 0 |
| `0x60` / 3077 | VC7.1 | 0 / 0 / 0 | 0 / 0 / 0 |

The header does not say which object a function came from. The VC7.0 and VC7.1 units in this project are byte-identical, but the original objects carry neither stamp.

### Why Service Pack 5

Until December 2026 this project used the original release (12.00.8168). It gives most of the game code, but not all:

* Every function that matched with the release compiler also matches with Service Pack 5, a few of them after a small change to the source.
* `Script::Execute` (0x005028a0, 11,558 bytes) and 17 smaller functions match with Service Pack 5 only, from the same source. In `Script::Execute` the original cleans up the stack after each of 42 `ConsolePrintf` calls in a row; the release compiler joins those cleanups whatever the source looks like.

Other service packs have not been ruled out. The differences are described in [vc6-idioms.md](vc6-idioms.md), under "What Service Pack 5 changes". With the release compiler a full build reports mismatches: check the version that `get_vc6.py` prints, or run `CL.EXE` without arguments.

## Getting the compiler

Visual C++ 6.0 is proprietary and is **not distributed by this project**. Microsoft no longer sells it, and there is no free official download. Legitimate sources:

* your own Visual Studio 6.0 or Visual C++ 6.0 disc (Professional or Enterprise, any edition with the optimizing compiler, so **not** the Learning/Introductory edition),
* a used boxed copy with its license (check that the license allows transfer),
* a Visual Studio (MSDN) subscription, if its downloads still include it.

Please don't link to copies from abandonware or mirror sites in this project.

With the media in hand, one command extracts just the compiler, checks it under Wine, and reports its version:

```sh
python3 tools/get_vc6.py /path/to/VS6_disc1.iso ~/vc6       # or a mounted disc / installed folder
python3 tools/get_vc6.py --service-pack vs6sp5.exe ~/vc6    # apply Service Pack 5
export MW_MSVC_ROOT=~/vc6/VC98
```

The service pack is needed as well: `vs6sp5.exe`, or the Service Pack 5 disc that came with later copies and MSDN subscriptions. The second command lays its compiler files over the ones from the disc. To keep the release compiler too, copy the folder first and apply the service pack to the copy.

The tool copies only `VC98/Bin`, `Include` and `Lib`, plus `MSPDB60.DLL` next to `CL.EXE`.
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

## The Processor Pack for NetImmerse

The Processor Pack is a Microsoft add-on for Visual C++ 6.0 Service Pack 5. It
replaces the code generator, `C2.DLL`, with version 13.00.9044. NetImmerse
(about `0x00693ec0`-`0x00727530`) was built with it and without `/G6`:

- A last call that passes arguments can become a jump. Plain VC6 never
  does this. See `CriticalSection::Enter` in [vc6-idioms.md](vc6-idioms.md).
- After `fnstsw ax`, Service Pack 5 tests a float comparison with
  `test ah,40h`, or with `test ah,1` or `test ah,41h` and `je`. The Processor
  Pack uses `test ah,5` or `test ah,44h`, and without `/G6` also
  `and eax,100h` or `and eax,4100h`. NetImmerse has none of the first kind and
  the game code has none of the second.

Units built with it carry `"compiler": "vc6pp"` and their own flags without
`/G6` in `build/units.json`. Make a copy of the Service Pack 5 folder, apply
the Processor Pack (`vcpp5.exe`) to the copy, and point the tools at it:

```sh
export MW_MSVC_ROOT_VC6PP="$HOME/vc6pp/VC98"   # folder containing Bin/CL.EXE
```

Keep the plain Service Pack 5 folder for game code. The Processor Pack is
proprietary and is not distributed here.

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
