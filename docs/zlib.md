# zlib 1.1.3 in Morrowind.exe

Morrowind links a prebuilt zlib 1.1.3 into the library area.  The objects
were compiled with **Visual C++ .NET 2003 (VC7.1)**, not the VC6 compiler
used for the game code, and linked by the VC6 linker.  All **21 zlib
functions present in the executable** now match byte for byte.

The public 1.1.3 sources are in [`src/zlib/`](../src/zlib/) with their
original copyright notices.  Only comments were added; no function bodies
were rewritten and no assembly was used.

## Address ranges

The ranges below are half-open and exclude alignment padding.  CRT helpers
are interleaved with the zlib code, so a source file's functions are not
always contiguous.

| Source | Range | Linked functions |
|---|---|---|
| `inflate.c` | `0x0067f242`-`0x0067f722` | `inflateReset` `0x0067f242`, `inflateEnd` `0x0067f281`, `inflateInit2_` `0x0067f2bf`, `inflateInit_` `0x0067f3a4`, `inflate` `0x0067f3bb` |
| `infblock.c` | `0x0068ef31`-`0x0068f7f8` | `inflate_blocks_reset` `0x0068ef31`, `inflate_blocks_new` `0x0068ef9c`, `inflate_blocks` `0x0068f029`, `inflate_blocks_free` `0x0068f7c4` |
| `adler32.c` | `0x0068f7f8`-`0x0068f911` | `adler32` `0x0068f7f8` |
| `zutil.c` | `0x0068f911`-`0x0068f92d` | `zcalloc` `0x0068f911`, `zcfree` `0x0068f921` |
| `infcodes.c` | `0x006913c1`-`0x0069196a` | `inflate_codes_new` `0x006913c1`, `inflate_codes` `0x006913f5`, `inflate_codes_free` `0x00691959` |
| `inftrees.c` | `0x0069196a`-`0x00691ea0` | `huft_build` `0x0069196a`, `inflate_trees_bits` `0x00691cef`, `inflate_trees_dynamic` `0x00691d6e`, `inflate_trees_fixed` `0x00691e71` |
| `infutil.c` | `0x00691ea0`-`0x00691fb5` | `inflate_flush` `0x00691ea0` |
| `inffast.c` | `0x00693bfd`-`0x00693eb2` | `inflate_fast` `0x00693bfd` |

CRT routines are interleaved after `inflate.c`: `calloc` at `0x0067f722`,
`free` at `0x0067f764`, `memcpy` at `0x0067f7c0` and `memset` at
`0x0067f7e3`.  `_inflate_mask` is the shared 32-bit mask table at
`0x007c29a0`; it is named in `build/symbols.json`.

No functions from `deflate.c`, `trees.c`, `crc32.c`, `compress.c`,
`uncompr.c` or `gzio.c` were found in the image.  They were link-eliminated
because the executable only needs the inflate side (plus the two
allocators).  The 21 linked functions are therefore **21/21 matched**, out
of the 95 functions defined by the complete 1.1.3 source tree.

## Compiler and flags

The executable's linker version is 6.0, but that only identifies the final
link.  The zlib objects match VC7.1:

| Unit | Flags |
|---|---|
| `adler32.c`, `infblock.c`, `infcodes.c`, `inffast.c`, `inflate.c`, `inftrees.c`, `infutil.c` | `/O2 /Os /G5 /GX /MD` |
| `zutil.c` | `/O2 /Os /G5 /GX /MT` |

`zutil.c` needs the static CRT (`/MT`): its `zcalloc`/`zcfree` bodies call
the local `calloc`/`free` thunks directly, while `/MD` emits import-table
calls.  The other files have no CRT references that affect their code, so
they match with either runtime; `/MD` is recorded to mirror the rest of the
library build.

The decisive evidence for VC7.1 is `huft_build`.  It is 901 bytes and takes
its seventh argument in EAX with the rest on the stack, a calling
convention VC6 never emits.  VC7.1 13.10.3077's `/O2 /Os /G5` output is
byte-identical, including the wrapper scheduling (`test eax,eax; mov
[ebp+0x18],eax`).  VC6 release, SP5, the VC6 Processor Pack, Watcom 10/11
and Borland C++ 5.5 were tried and do not match.

Each zlib unit records this in `build/units.json`:

```json
{
  "source": "src/zlib/inftrees.c",
  "module": "zlib",
  "compiler": "vc71",
  "flags": ["/O2", "/Os", "/G5", "/GX", "/MD"]
}
```

`compiler` defaults to `vc6`, so existing units are unchanged.  The tools
locate VC6 with `MW_MSVC_ROOT` and VC7.1 with `MW_MSVC_ROOT_VC71`.

## Reproduce

```sh
export MW_IMAGE=/path/to/Morrowind.exe
export MW_MSVC_ROOT=/path/to/vc6/VC98
export MW_MSVC_ROOT_VC71=/path/to/Visual\ C++\ Toolkit\ 2003
# Under Wine, use one prefix for both toolchains, or set
# MW_WINEPREFIX_VC71 separately from MW_WINEPREFIX:
# export MW_WINEPREFIX_VC71=$HOME/.wine-vc71

python3 tools/build_and_match.py --only src/zlib -j 8
```

Expected final line:

```
21 functions in 8 units: match 21
matched bytes: 7556
```

`docs/toolchain.md` explains how the VC7.1 compiler is selected.
