# IJG libjpeg 6a in Morrowind.exe

Morrowind links **IJG libjpeg 6a** (`"6a  7-Feb-96"` at VA `0x0074ccbc`).  The
copy is Microsoft's shipped `jpglib6a` variant, not an unmodified IJG build:
it uses an `unsigned char` `boolean`, Microsoft's MMX/Pentium IDCT dispatch,
and a stripped-down error reporter.  The source is under
[`src/libjpeg/`](../src/libjpeg/) with its IJG license headers intact.  The
reconstruction is hand-adapted C; the Intel MMX/Pentium IDCT assembly routines
are external and are intentionally not reimplemented as naked assembly.

## Version and linked modules

The image contains the 6a copyright string and **not** the 6b string.  The
game only decompresses images.  Compressor modules (`jc*.c`), `jdatasrc.c`,
`jdtrans.c`, and the DOS/ANSI/name memory backends are not linked.  The
decoder uses `jmemnobs.c` as its memory backend.

Linked source modules and approximate ranges:

| Module(s) | Range | State |
|---|---|---|
| `jutils.c` | `0x0067dbb3`-`0x0067dc5f` | 5/5 matched |
| `jcomapi.c` | `0x0067ebd3`-`0x0067ec48` | 4/4 matched (VC6 unit) |
| `jerror.c` | `0x00678eac`-`0x006790b0` | 6/6 matched |
| `jdapimin.c` | `0x006772a2`-`0x0067767e` | 4 matched; unused API stripped |
| `jdapistd.c` | `0x0067767e`-`0x0067786c` | 2 matched; remaining API differs |
| `jdmarker.c` | `0x0067786c`-`0x00678eac` | 16 matched; `get_dht` differs |
| `jdinput.c` | `0x0067dc91`-`0x0067e1aa` | 5 matched; 3 differ |
| `jdmaster.c` | `0x0067ec48`-`0x0067f242` | 6 matched; 2 differ |
| `jmemmgr.c` | `0x0067e1aa`-`0x0067ebd3` | 8 matched; 7 differ |
| `jmemnobs.c` | `0x0068968a`-`0x006896b1` | 3 matched; folded/absent helpers |
| `jdcoefct.c` | `0x00689cc2`-`0x0068a926` | 8 matched; smooth path differs |
| `jdmainct.c` | `0x006896b1`-`0x00689bef` | 7 matched; 2 differ |
| `jdhuff.c` | `0x0068a926`-`0x0068b238` | 5 matched; 2 differ |
| `jdphuff.c` | `0x0068b238`-`0x0068bdac` | 5 matched; 2 differ |
| `jddctmgr.c` | `0x0068be0d`-`0x0068c038` | 2/2 matched |
| `jdpostct.c` | `0x0068c038`-`0x0068c2e2` | 5/5 matched |
| `jdsample.c` | `0x0068c2e2`-`0x0068c8df` | 9 matched; `jinit_upsampler` differs |
| `jdcolor.c` | `0x0068c8df`-`0x0068ceaa` | 4 matched; 2 differ |
| `jdmerge.c` | `0x0068d136`-`0x0068d4a3` | 3 matched; 4 differ |
| `jquant2.c` | `0x0068d518`-`0x0068e52b` | 13 matched; 4 differ |
| `jquant1.c` | `0x0068e52b`-`0x0068ef31` | 9 matched; 7 differ |
| `jidctred.c` | `0x00690a38`-`0x00690f0b` | 3/3 matched |
| `jidctint.c` dispatcher | `0x00690f48` | C dispatcher matched |
| `jidctfst.c` dispatcher | `0x00690f94` | C dispatcher matched |
| `jidctflt.c` | `0x00690fe0`-`0x006913c1` | `jpeg_idct_float` still differs |

The MMX/Pentium IDCT bodies are at `0x00691fb5`, `0x00692417`,
`0x00692acf` and `0x00692e2a`.  They are vendor assembly; the C dispatchers
call them through the external names `pidct8x8llm`, `midct8x8llm`,
`pidct8x8aan` and `midct8x8aan`.

## Configuration changes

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
probes it with `IsMMX()`; `jdhuff.c` exports `process_restart` and marks
`decode_mcu` `__cdecl`; `jmemmgr.c` uses `size_t` for
`total_space_allocated`; `jerror.c` omits the `fprintf` from
`output_message` (the game supplies its own output path).

## Compiler and flags

Most decoder objects match **Visual C++ .NET 2003 (VC7.1) 13.10.3077** with
`/O2 /Os /G5 /GX /MT`.  `jcomapi.c` is the exception: all four functions match
**VC6 12.00.8168** with `/O2 /Os /G6 /GX /MT`.  `build/units.json` records the
per-unit compiler and flags.  `jpeg_idct_float` was also tried with VC7.0 and
VC7.1 without reproducing its x87 conversion sequence; it remains unmatched.

## Current status

**134 linked functions are registered and match byte-for-byte (26,930
bytes).**  The registered recipe has no mismatches; `build_and_match.py
--only src/libjpeg` reports `match 134`.  The remaining linked functions are
left out of `build/units.json`, with `NOT MATCHING YET` notes in their source
files.  They fall into three groups:

1. compiler-scheduling differences (MSVC emits `mov [mem],0`/later store order
   where the original has `and [mem],0`/source order), mostly in `jmemmgr`,
   `jdhuff`, `jdinput`, and the quantizers;
2. `jinit_*`/API functions with small code or literal-layout differences;
3. the vendor MMX/Pentium IDCT assembly bodies and `jpeg_idct_float`, which
   are not stock C and are excluded by the no-naked-assembly rule.

## Reproduce

```sh
export MW_IMAGE=/path/to/Morrowind.exe
export MW_MSVC_ROOT=/path/to/VC98
export MW_MSVC_ROOT_VC71=/path/to/Visual\ C++\ Toolkit\ 2003
# VC7.0 is only used in the exploratory jidctflt experiment:
export MW_MSVC_ROOT_VC70=/path/to/VC7.0

python3 tools/build_and_match.py --only src/libjpeg -j 8
```

Expected line:

```
134 functions in 24 units: match 134
matched bytes: 26930
```
