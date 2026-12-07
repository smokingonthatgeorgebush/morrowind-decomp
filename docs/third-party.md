# Third-party code linked into Morrowind.exe

This page records what the executable links besides the game's own C++.
Everything here was established by reading `Morrowind.exe` statically
(PE headers, import table, strings, the function index and direct call
scanning); no code was executed, patched or unpacked.  Unconfirmed claims are
marked **HYPOTHESIS**.

## Linked libraries

| Library | Evidence in the image | Compiler | Address range |
|---|---|---|---|
| **Microsoft D3DX8** (static) | No `d3dx8*.dll` import (see below); D3DX PSGP strings `Software\Microsoft\Direct3D`, `DisableMMX`, `GenuineIntel`, `DisableD3DXPSGP` at `0x0074c394`-`0x0074c3d3`, referenced from `0x00676f1a`-`0x00677224`; D3DX/D3D HRESULTs `0x88760b59` and `0x8876086c`; the image-format dispatcher at `0x0066d8ed` returns `0x88760b59` (`D3DXERR_INVALIDDATA`) | not established; **HYPOTHESIS:** VC7.0 or VC6 | `0x00667362`-`0x00693ec0` (the whole static block) |
| **IJG libjpeg 6a** | `JCOPYRIGHT` 6a string; all JPEG error strings at `0x0074c5f0`-`0x0074d628`; 177 linked decoder functions | **VC7.0** (byte-identical rebuild; two routines need the VC6 adapters) | `0x006772a2`-`0x00692e2a` |
| **libpng 1.0.5** | Version string `1.0.5` at `0x0074d758`; libpng messages `Incompatible libpng version...`, `Not a PNG file`, IHDR/PLTE/tRNS errors at `0x0074d828`-`0x0074e4d8`; 56 read-side functions matched | **VC7.0** (byte-identical rebuild; Microsoft read-only `pngconf`) | `0x006790b0`-`0x00680b1c`, plus `0x0067b33e`-`0x0067b625` and `0x0067f764`-`0x0067f7e3` |
| **zlib 1.1.3** | `1.1.3` at `0x0074d820`; zlib error strings at `0x0074d7e4`-`0x0074d80c` and inflate messages at `0x0074df70`-`0x0074dfc4`; all 21 linked zlib functions matched | **VC7.1** (byte-identical rebuild) | `0x0067f242`-`0x00693bfd` (interleaved) |
| **NetImmerse 4.0** | The `Ni*` class/RTTI strings and the `NiTGAReader`/`NiDDSReader`/`NiBMPReader` names; engine code is reconstructed under `src/ni/` | VC6 (game toolchain) | outside the D3DX block; not public source |

The D3DX block is **not** one neat library image: the VC6 linker pulled
object files in dependency order, so libpng, libjpeg and zlib functions are
interleaved (for example, libjpeg continues at `0x0067dbb3` after libpng
code, zlib sits at `0x0067f242`, then libjpeg resumes at `0x0068968a`).
The block boundaries above are the useful coarse labels; the per-library
ranges are spans, not disjoint intervals.

## Is D3DX8 statically linked?

**Yes.**  The import table contains 14 DLLs but no `d3dx8.dll` (or any
`d3dx8*.dll`); the only Direct3D import is `d3d8.dll!Direct3DCreate8` at IAT
slot `0x00746430`.  Yet the image contains D3DX's processor-specific-graphics
path (PSGP) strings and dispatcher code, D3DX HRESULT values, and a complete
texture/image loader that is called directly by game code.  The import table
therefore proves the D3DX code is linked into `Morrowind.exe`, not loaded from
the redistributable DLL.

There are no exported D3DX function names and no D3DX error *strings*; the
only literal containing `D3DX` is `DisableD3DXPSGP`.  That is consistent with
a static library whose public names were not exported in the final link.

### Address range

`0x00667362`-`0x00693ec0`.

* `0x00667350`-`0x00667361` are three 6-byte game import thunks
  (`DirectInput8Create`, an ordinal, `Direct3DCreate8`); each is called from
  game code at `0x00401b10`, `0x004061d0` and `0x004f6190`.
* `0x00667362` is the first function reachable only from inside the block.
* `0x00693bfd` is `inflate_fast` (last third-party function, ends
  `0x00693e82`); the padding runs to `0x00693ec0`, where game/CRT code resumes
  (`call [0x00746070]; mov [0x007dd500], eax; ret`).
* **HYPOTHESIS:** the exact boundary is inferred from the call graph and the
  linker's padding, not from a symbol table.

The function index notes record this as a separate third-party region; do not
add matches inside it.  Progress reporting classifies by address first: every
matched function in this range is third-party, whatever source file it lives
in.  The 121 generated helpers formerly under `src/game/` were moved to
`src/d3dx/` and are reported as “D3DX8 support code (generated/asm)”, not as
game code or NetImmerse.

## Call graph: how game code reaches libjpeg and zlib

Only one direct call to `jpeg_CreateDecompress` exists in the image, and the
few direct calls to zlib entry points all come from the same D3DX PNG decoder.
Both chains start in game code and pass through D3DX:

### JPEG

```
game 0x006500c0  CA_Water3::LoadTexture              (name inferred, see HYPOTHESIS)
  -> 0x00668592  15-argument D3DX texture-from-memory wrapper
    -> 0x00667f1f  D3DX texture/image API implementation
      -> 0x0066d8ed  D3DX image-format dispatcher (returns D3DXERR_INVALIDDATA)
        -> 0x0066c5fa  D3DX JPEG decoder branch
          -> 0x006772a2  jpeg_CreateDecompress
             then jpeg_read_header, jpeg_start_decompress,
                  jpeg_read_scanlines (2 calls), jpeg_finish_decompress
```

`0x0066c5fa` is the **only** caller of `jpeg_CreateDecompress`,
`jpeg_read_header`, `jpeg_start_decompress` and `jpeg_finish_decompress`.
The dispatcher `0x0066d8ed` selects among seven format handlers
(`0x0066d8bd`, `0x0066c5fa`, `0x0066c86a`, `0x0066cfe6`, `0x0066d57c`,
`0x0066cd11`, `0x0066bea2`); the one at `0x0066bea2` is a BMP/DIB decoder
(bit-depth and palette handling), and `0x0066cfe6` is the PNG branch.

Game callers of `0x006500c0`: `0x006503a0` (loads `Droplet1.bmp`) and
`0x00650800` (water shaders and `Droplet1.bmp`).  None of `0x006500c0`,
`0x006503a0`, `0x00650800`, `0x00668592`, `0x00667f1f`, `0x0066d8ed` or
`0x0066c5fa` has an MWSE name.  The nearest MWSE name is `0x0064fe20`
`TES3_DrawMovieFrame`, which is not on this path.

### zlib / PNG

```
game (same D3DX entry points as above)
  -> 0x0066d8ed  D3DX image-format dispatcher
    -> 0x0066cfe6  D3DX PNG decoder (libpng)
      -> 0x006791ce  libpng/D3DX helper      -> inflateInit_ (0x0067f3a4)
      -> 0x00679464  libpng/D3DX helper      -> inflate (0x0067f3bb)
      -> 0x006808f8  libpng/D3DX helper      -> inflate (0x0067f3bb)
      -> 0x00679858  libpng/D3DX helper      -> inflateEnd (0x0067f281)
```

`inflateInit_` has exactly one caller (`0x006791ce`), `inflate` has two
(`0x00679464`, `0x006808f8`) and `inflateEnd` has two (`0x00679858`, plus
`inflateInit2_`'s own error path at `0x0067f2bf`).  All are libpng/D3DX
functions; **no game function calls zlib directly**.  The same is true of
`jpeg_CreateDecompress`: game code goes through D3DX, never through libjpeg.

### What this means

* The game's own C++ calls D3DX, not libjpeg or zlib.
* `libjpeg` is linked because D3DX's generic texture loader supports JPEG.
* `zlib` is linked because D3DX's PNG decoder (libpng) supports PNG.
* libpng 1.0.5 is the read-only Microsoft build documented in
  [libpng.md](libpng.md); 56 linked functions are matched, with the remaining
  linked read-path functions listed there as unmatched.
* **HYPOTHESIS:** Morrowind's shipped assets use TGA/BMP (plus a NetImmerse
  DDS reader) rather than JPEG/PNG; no `.jpg` or `.png` filename literals
  exist in the game's data sections.  The JPEG/PNG paths are most likely
  reached only when a texture file (including a mod-supplied one) is actually
  a JPEG or PNG.

## Unconfirmed claims

* **HYPOTHESIS:** `0x00667f1f` is `D3DXCreateTextureFromFileInMemoryEx` (or
  that API's internal implementation).  Its 15-argument public wrapper
  `0x00668592` and its use of `D3DERR_INVALIDCALL` fit, but no imported or
  embedded symbol proves the name.
* **HYPOTHESIS:** `0x006500c0` is `CA_Water3::LoadTexture`; the name comes
  from its own error string `CA_Water3::LoadTexture error loading texture!`
  and its `textures\NVWater\` path.  MWSE does not name it.
* **HYPOTHESIS:** the outer D3DX code was compiled with VC7.0 or VC6;
  libjpeg (VC7.0), libpng (VC7.0) and zlib (VC7.1) are confirmed by
  byte-identical reconstruction.  D3DX could be VC6 plus imported
  VC7-built codec objects.
* **HYPOTHESIS:** the internal libpng routine roles (zlib init, row
  decompression, read end) are inferred from their strings and call shape;
  only the zlib entry points and their direct callers were traced.
* **HYPOTHESIS:** the exact library packaging (one D3DX static library versus
  D3DX plus separate Microsoft `jpglib6a`/`pnglib`/`zlib` libraries) cannot
  be recovered from the linked image; only the object ordering and compiler
  differences are visible.
* **HYPOTHESIS:** a few existing generic matches inside
  `0x00667362`-`0x00693ec0` (small template getters/constructors and PSGP
  dispatch thunks under `src/game/`) are D3DX support code that the early
  matcher labelled as game code.  They are not relabelled in this PR because
  units.json mixes them with addresses outside the region; treat the region
  as third-party when picking future targets.
