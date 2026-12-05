# IJG libjpeg 6a in Morrowind.exe

Morrowind links **IJG libjpeg 6a** (`"6a  7-Feb-96"` at VA `0x0074ccbc`).  The
copy is Microsoft's shipped `jpglib6a` variant, not an unmodified IJG build:
it uses an `unsigned char` `boolean`, Microsoft's MMX/Pentium IDCT dispatch,
a Microsoft 64-bit Huffman bit buffer, and a stripped-down error reporter.
The source is under [`src/libjpeg/`](../src/libjpeg/) with its IJG license
headers intact.

The reconstruction is hand-adapted C plus the approved vendor MMX sources
under [`src/libjpeg/vendor/`](../src/libjpeg/vendor/).  Those files keep
their Intel/.NET Foundation notices and are not CC0; see
`build/asm_sources.json`.  The remaining AAN IDCT bodies are vendor assembly
and still need reconstruction from the target instruction stream.

## Version and linked modules

The image contains the 6a copyright string and **not** the 6b string.  The
game only decompresses images.  Compressor modules (`jc*.c`), `jdatasrc.c`,
`jdtrans.c`, and the DOS/ANSI/name memory backends are not linked, so they
are not kept in `src/libjpeg/`; that directory now contains only linked
decoder sources, headers, and the two VC6 build adapters.

Linked source modules and ranges:

| Module(s) | Range | State |
|---|---|---|
| `jutils.c` | `0x0067dbb3`-`0x0067dc5f` | 5/5 matched |
| `jcomapi.c` | `0x0067ebd3`-`0x0067ec48` | 4/4 matched (VC7.0) |
| `jerror.c` | `0x00678eac`-`0x006790b0` | 6/6 matched |
| `jdapimin.c` | `0x006772a2`-`0x0067767e` | 6 matched; four unused API functions are stripped |
| `jdapistd.c` | `0x0067767e`-`0x0067786c` | 3 matched; three unused API functions are stripped |
| `jdmarker.c` | `0x0067786c`-`0x00678eac` | 17/17 matched |
| `jdinput.c` | `0x0067dc91`-`0x0067e1aa` | 8/8 matched (two via the VC6 adapter) |
| `jdmaster.c` | `0x0067ec48`-`0x0067f242` | 7 matched; `jpeg_new_colormap` is stripped |
| `jmemmgr.c` | `0x0067e1aa`-`0x0067ebd3` | 14/15 matched (two via the VC6 adapter) |
| `jmemnobs.c` | `0x0068968a`-`0x006896b1` | 4 linked no-op addresses matched; four source helpers are folded |
| `jdcoefct.c` | `0x00689cc2`-`0x0068a926` | 9 matched; `dummy_consume_data` is folded |
| `jdmainct.c` | `0x006896b1`-`0x00689bef` | 9/9 matched |
| `jdhuff.c` | `0x0068a926`-`0x0068b238` | 7/7 matched |
| `jdphuff.c` | `0x0068b238`-`0x0068be0d` | 7/7 matched |
| `jddctmgr.c` | `0x0068be0d`-`0x0068c038` | 2/2 matched |
| `jdpostct.c` | `0x0068c038`-`0x0068c2e2` | 5/5 matched |
| `jdsample.c` | `0x0068c2e2`-`0x0068c8df` | 10/10 matched |
| `jdcolor.c` | `0x0068c8df`-`0x0068cfcb` | 7/7 matched (YCbCr MMX dispatcher + vendor body) |
| `jdmerge.c` | `0x0068cfcb`-`0x0068d518` | 7/7 matched |
| `jquant2.c` | `0x0068d518`-`0x0068e52b` | 15 linked addresses matched; two helpers inlined, one folded |
| `jquant1.c` | `0x0068e52b`-`0x0068ef31` | 13 linked addresses matched; three helpers inlined, one folded |
| `jidctred.c` | `0x00690a38`-`0x00690f0b` | 3/3 matched |
| `jidctint.c` dispatcher | `0x00690f48` | C dispatcher matched |
| `jidctfst.c` dispatcher | `0x00690f94` | C dispatcher matched |
| `jidctflt.c` | `0x00690fe0`-`0x006913c1` | 1/1 matched (VC7.0) |
| vendor `miint.c` / `piint.c` | `0x00692417` / `0x00691fb5` | LLM IDCT bodies matched |
| vendor `mcbcr.c` | `0x0068cb50` | YCbCr MMX body matched |

The vendor MMX/Pentium IDCT bodies are at `0x00691fb5`, `0x00692417`,
`0x00692acf` and `0x00692e2a` (sizes 1,122, 1,720, 859 and 3,539 bytes).
`pidct8x8llm`/`midct8x8llm` are matched from the Intel MMX C sources in
`src/libjpeg/vendor/`; `pidct8x8aan`/`midct8x8aan` remain.  The C
dispatchers call them through the external names `pidct8x8llm`,
`midct8x8llm`, `pidct8x8aan` and `midct8x8aan`.  The symbols also appear in
D3DX-derived code, which is consistent with Microsoft's JPEG/D3DX lineage.

## Configuration and source patches

`src/libjpeg/jconfig.h` follows Microsoft's configuration:

* `HAVE_BOOLEAN` and `typedef unsigned char boolean` (not the stock
  `typedef int boolean`); this makes `jpeg_decompress_struct` exactly `0x1a8`
  bytes, which the game passes to `jpeg_CreateDecompress`.
* `FAR` empty for the 32-bit flat model.
* `SHORTxSHORT_32`, `INLINE __inline`, `NO_GETENV`, `J_SIZEOF(x)`.
* The normal IJG `HAVE_PROTOTYPES`, `HAVE_STDDEF_H`, `HAVE_STDLIB_H`, etc.

`jmorecfg.h` uses `MULTIPLIER short`.  `jpegint.h` declares the method
pointer as `boolean (__cdecl *decode_mcu)(...)` and adds `IsMMX()` and
`vfMMXMachine`.  `jdhuff.h` carries the Microsoft 64-bit `get_buffer_64`
MMX bit-buffer members.  `jutils.c` defines `vfMMXMachine`; `jdapimin.c`
probes it with `IsMMX()`; `jdhuff.c` exports `process_restart`, marks
`decode_mcu` `__cdecl`, and initializes both the 32-bit and 64-bit bit
buffers in `start_pass_huff_decoder`; `jmemmgr.c` uses `size_t` for
`total_space_allocated`; `jerror.c` omits the `fprintf` from
`output_message` (the game supplies its own output path).

`src/libjpeg/jmemmgr_vc6.c` and `src/libjpeg/jdinput_vc6.c` are build
adapters: each includes the IJG source verbatim and builds it a second time
with VC6.  They exist because two jmemmgr request routines and the jdinput
reset/init pair retain VC6's store order and `and [mem],0` codegen; the rest
of the same files match VC7.0.  Only those routines are registered from the
adapter objects.  They are not second implementations.

The vendor MMX sources are compiled with `/DJPEG_MMX_SUPPORTED`,
`/DJPEG_X86_SUPPORTED` and the `CLR_*` integer typedefs.  The `piint.c`
constants used in inline `imul` operands are macros rather than `static
const` values, because the original object encoded them as immediates.  The
YCbCr dispatcher uses `_mm_empty()` so the approved source contains no naked
inline asm.

## Compiler and flags

Most decoder objects match **Visual C++ .NET 2002 (VC7.0) 13.00.9466** with
`/O2 /Os /G6 /GX /MT`.  VC7.0's `/Os` scheduler emits the original's
`and BYTE PTR [mem],0` stores and preserves the store order that VC7.1
rewrites; that difference accounted for nearly every previous mismatch.
`jpeg_idct_float` also matches this recipe, including its `__ftol2` calls
(named at `0x0072769e`).

`jcomapi.c` also matches VC7.0 `/O2 /Os /G6`: all four functions, including
the two allocator routines whose `sent_table = FALSE` store VC7.1 rewrites
from `and` to `mov` (9-10 bytes).  The VC6 units are therefore only the two
small adapter files described above, not a compiler exception for the whole
library.

`build/units.json` records the per-unit compiler and flags.

## Current status

**174 of the 177 linked libjpeg addresses are registered and match
byte-for-byte (41,214 bytes); 98.3%.**  `build_and_match.py --only
src/libjpeg` reports `match 174` in 30 units.  The remaining three addresses
are:

1. `_jinit_memory_mgr` at `0x0067eb1f` (180 bytes): the stock C compiles to
   182 bytes under every VC6, VC6 SP4/SP5, VC5, VC7.0 and VC7.1 recipe
   tried; the original holds one fewer callee-saved register.  No source
   permutation found so far reproduces the allocation.
2. `pidct8x8aan` at `0x00692acf` (859 bytes) and `midct8x8aan` at
   `0x00692e2a` (3,539 bytes).  These Intel/D3DX fast-IDCT bodies are not in
   the public MS/Intel source set; they still need approved vendor assembly.

Several source functions do not have their own linked address: the
`jmemnobs` no-op helpers, `dummy_consume_data` and the empty
`finish_pass_*` functions were folded by the linker; the tiny quantizer
helpers were inlined; and the unused public API functions were stripped.
They are not counted as missing linked functions.

## Reproduce

```sh
export MW_IMAGE=/path/to/Morrowind.exe
export MW_MSVC_ROOT=/path/to/VC98
export MW_MSVC_ROOT_VC70=/path/to/VC7.0
export MW_MSVC_ROOT_VC71=/path/to/Visual\ C++\ Toolkit\ 2003

python3 tools/build_and_match.py --only src/libjpeg -j 8
```

Expected line:

```
174 functions in 30 units: match 174
matched bytes: 41214
```
