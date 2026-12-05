# zlib 1.1.3 in Morrowind.exe

The executable links zlib 1.1.3 in the library area around
`0x00679000`-`0x00694000`. The code is **not** 16-byte aligned and is
interleaved with CRT helpers, so the heuristic function index is coarse
in places. This page records the address ranges and the build recipe found
so far.

## Verified ranges

| Source | Executable range | Functions matched |
|---|---|---|
| `inflate.c` | `0x0067f242`-`0x0067f722` | `inflateReset`, `inflateEnd`, `inflateInit_` |
| `infblock.c` | `0x0068ef31`-`0x0068f7f8` | `inflate_blocks_reset`, `inflate_blocks_free` |
| `zutil.c` allocators | `0x0068f911`-`0x0068f92d` | `zcalloc`, `zcfree` |
| `adler32.c` | `0x0068f7f8`-`0x0068f911` | byte-identical with the Processor Pack C2 only |
| `infcodes.c` | `0x006913c1`-`0x0069196a` | `inflate_codes_new`, `inflate_codes_free` |
| `infutil.c` | `0x00691ea0`-`0x00691fad` | `inflate_flush` |

CRT routines are interleaved after `inflate`: `calloc` at `0x0067f722`,
`free` at `0x0067f764`, `memcpy` at `0x0067f7c0` and `memset` at
`0x0067f7e3`. Do not treat those as zlib source files.

The deflate/gzio/trees cluster starts near `0x006791ce` and includes the
default allocator wrappers at `0x0067b568`/`0x0067b5bb`; its per-function
ranges are still being repaired.

## Build flags

The verified inflate-family files use:

```
/O1 /Ob2 /G6 /GX /MD
```

`infutil.c` matches with `/O2 /Ob2 /G6 /GX /MD /Os`.

`zutil.c` requires the **static CRT**:

```
/O1 /Ob2 /G6 /GX /MT
```

With `/MT` its allocators call the local `calloc`/`free` CRT thunks
directly instead of the import table, which is what the executable does.
Files that never call the CRT directly match with either runtime flag.

## Compiler

The stock VC6 12.00.8168 compiler and VC6 SP5 both reproduce the size and
almost all bytes of the inflate files, but differ on constant
materialisation. For example, `adler32` is 281 bytes but has three bytes
different at `+0x1a`: the retail compiler emits `push 1; pop eax`, while
the original contains `xor eax,eax; inc eax`.

The **VC6 Processor Pack C2.DLL** (the free `vcpp5.exe` add-on) reproduces
`adler32` exactly. It is therefore the compiler to use for `src/zlib/`.
It cannot be used for the rest of the game: a full build with that C2
produces 303 mismatches in game code, so zlib units need their own
per-unit compiler selection once the tooling supports it.

## Current status

10 of the 92 functions defined by the 14 zlib 1.1.3 source files are
registered and verified with the approved toolchain. The remaining
functions are left unregistered with `NOT MATCHING YET` notes; most need
the Processor Pack C2 and repaired function boundaries.

## Reproduce

```sh
export MW_IMAGE=/path/to/Morrowind.exe
export MW_MSVC_ROOT=/path/to/VC98
python3 tools/build_and_match.py --only src/zlib/inflate.c
python3 tools/build_and_match.py --only src/zlib/infblock.c
python3 tools/build_and_match.py --only src/zlib/infcodes.c
python3 tools/build_and_match.py --only src/zlib/infutil.c
python3 tools/build_and_match.py --only src/zlib/zutil.c
```
