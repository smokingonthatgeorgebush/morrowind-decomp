# The target: Morrowind.exe 1.6.1820

Facts gathered from the Game of the Year executable. No code from the binary is reproduced here.

## Identity

| | |
|---|---|
| FileVersion | 1.6.1820 |
| Machine | x86 (i386), PE32, image base `0x00400000` |
| Linker | 6.0 (Visual C++ 6.0) |
| Runtime | MSVCRT.dll, MSVCP60.dll |
| Graphics / input / audio | Direct3D 8 (`d3d8.dll`), DirectInput 8, DirectSound, Bink video (`binkw32.dll`) |

Accepted copies and their SHA-256 fingerprints are in `build/image_check.json`.

## Sections

| Section | Start | Size | Notes |
|---|---|---|---|
| `.text` | `0x00401000` | `0x3351f2` | main code |
| `TAKEOUT_` | `0x00737000` | `0xe7b0` | extra code section, ~167 functions; purpose unknown |
| `.rdata` | `0x00746000` | `0x1d8da` | constants, vtables, import tables |
| `.data` | `0x00764000` | `0x7baf0` | globals (partly uninitialised) |
| `.data1` | `0x007e0000` | `0x8e0` | |
| `.rsrc` | `0x007e1000` | `0x2958` | version info, icons |
| `.bind` | `0x007e4000` | `0x56000` | Steam release only: Steam DRM stub. Not game code, never analysed |

The Steam copy's entry point is inside `.bind`, and its PE timestamp is scrambled. `.text`, `TAKEOUT_`, `.rdata` and `.data` are stored in plain form.

## Code layout

* Release code is aligned to 16 bytes and padded with `0x90`. That makes function starts easy to find (`tools/scan_functions.py`).
* There is **no relocation table**, so every absolute address in the code is matched by name (`build/symbols.json`) or by content (literals).
* The import thunks and CRT stubs near `0x00727560` are packed without alignment.
* Function index: 31,097 functions, 3,210,244 bytes (29,786 at first; 1,311 more came from splitting merged starts, where a pushed address right after a `ret`/`jmp` starts a function). The heuristic scan and a full Ghidra 12.2 analysis agree on every start after merging (`scan_functions.py --ghidra`: 134 starts added, 10 jump/lookup tables folded back into their functions). About 92% of starts are confirmed by a direct call or a stored pointer, and all 725 game functions named by MWSE are starts in the index.

## Libraries linked in

| Library | Evidence |
|---|---|
| NetImmerse 4.0 (Numerical Design Ltd.) | "Copyright 2001 Numerical Design, Ltd.", 130 `Ni*` class name strings (NiNode, NiAVObject, NiDX8Renderer...) |
| D3DX8 (statically linked) | no `d3dx8*.dll` import, but D3DX PSGP strings (`DisableD3DXPSGP`), D3DX HRESULTs and the texture/image loader are in `.text`; see [third-party.md](third-party.md) |
| libpng 1.0.5 | version string `1.0.5` and libpng error messages; used by D3DX's PNG decoder; 56 read-side functions matched, see [libpng.md](libpng.md) |
| zlib 1.1.3 | version string `1.1.3` next to zlib error messages; matches `ZLIB_VERSION` in the 1.1.3 source |
| libjpeg 6a (IJG) | "Copyright (C) 1996, Thomas G. Lane" is exactly `JCOPYRIGHT` in 6a (6b says 1998) |

The D3DX8, libpng, zlib and libjpeg objects occupy the contiguous
`0x00667362`-`0x00693ec0` region; see [third-party.md](third-party.md) for the
call graph and compiler evidence.

## Names in the binary

* Almost no C++ RTTI (6 type descriptors), so class names come from NetImmerse's own RTTI strings, debug and error strings, and community research.
* Source paths left in the binary show the original tree: `D:\Projects\TES3\Morrowind\` (for example `NVWater\CA_Water3.h`, `NVWater\WaterCoupler.h`), and file names such as `TES3Container.cpp` and `TES3HandlerNew.cpp`.

## Source-file map

Every source file that includes the NetImmerse headers ends with static
initialisers that register .nif loaders (`NiStream::RegisterLoader("NiNode",
NiNode::CreateObject)`, one per class header, in include order), often
followed by the `<iostream>` objects. 962 such blocks were found
(`tools/scan_initializers.py`), so the exe holds at least that many source
files, each ending right after its block. These initialisers are about
15,000 functions (half of all functions, about 10% of the code bytes).
