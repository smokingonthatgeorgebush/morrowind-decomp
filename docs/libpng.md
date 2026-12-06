# libpng 1.0.5 in Morrowind.exe

Morrowind links a Microsoft build of **libpng 1.0.5** inside the static D3DX8
region.  The version is confirmed by the string `1.0.5` at `0x0074d758` and by
the libpng error messages at `0x0074d828`-`0x0074e4d8`; the public 1.0.5
sources in [`src/libpng/`](../src/libpng/) reproduce them byte for byte.

The linked copy is **read-only and reduced**, not a stock build: Microsoft
disabled the user-memory hooks and user transforms, kept only the ancillary
chunks D3DX understands (`gAMA`, `sRGB`, `tRNS`), removed the 0.x
compatibility branch from `png_create_read_struct`, and shrank `png_info`
from `0x2e` dwords to `0x10` dwords.  Those changes are marked
`/* MS pnglib: ... */` in the source.  Write, progressive-read and
application/test modules are link-eliminated.

## Address range

libpng code is interleaved with libjpeg and zlib object files inside the
D3DX block.  Its main span is **`0x006790b0`-`0x00680b1c`**, with additional
`png.c`/`pngmem.c`/`pngrio.c` objects at `0x0067b33e`-`0x0067b625` and
`0x0067f764`-`0x0067f7e3`.  The D3DX PNG entry point is `0x0066cfe6`; it
calls libpng, which in turn calls zlib (see
[third-party.md](third-party.md)).

## Matched functions

**56 linked functions (8,648 bytes) are registered and match byte for byte**
with VC7.0.  The `↳ libpng 1.0.5` row in the README is generated from these
units.

| Address | Size | Source | Function |
|---|---:|---|---|
| `0x006790b0` | 135 | `pngerror.c` | `_png_format_buffer` |
| `0x00679137` | 26 | `pngerror.c` | `_png_set_error_fn` |
| `0x00679184` | 37 | `pngerror.c` | `_png_chunk_error` |
| `0x006791a9` | 37 | `pngerror.c` | `_png_chunk_warning` |
| `0x006791ce` | 259 | `pngread.c` | `_png_create_read_struct` |
| `0x006792d1` | 371 | `pngread.c` | `_png_read_info` |
| `0x00679444` | 32 | `pngread.c` | `_png_read_update_info` |
| `0x0067980b` | 77 | `pngread.c` | `_png_read_image` |
| `0x006799fc` | 26 | `pngget.c` | `_png_get_valid` |
| `0x00679a16` | 22 | `pngget.c` | `_png_get_rowbytes` |
| `0x00679a2c` | 22 | `pngget.c` | `_png_get_channels` |
| `0x00679a42` | 41 | `pngget.c` | `_png_get_gAMA` |
| `0x00679a6b` | 43 | `pngget.c` | `_png_get_sRGB` |
| `0x00679a96` | 209 | `pngget.c` | `_png_get_IHDR` |
| `0x00679b67` | 51 | `pngget.c` | `_png_get_PLTE` |
| `0x00679c01` | 9 | `pngtrans.c` | `_png_set_bgr` |
| `0x00679c0a` | 18 | `pngtrans.c` | `_png_set_swap` |
| `0x00679c1c` | 25 | `pngtrans.c` | `_png_set_packing` |
| `0x00679c35` | 25 | `pngtrans.c` | `_png_set_interlace_handling` |
| `0x00679c4e` | 77 | `pngtrans.c` | `_png_set_filler` |
| `0x00679c9b` | 45 | `pngtrans.c` | `_png_do_swap` |
| `0x00679cc8` | 191 | `pngtrans.c` | `_png_do_bgr` |
| `0x00679d87` | 54 | `pngrtran.c` | `_png_set_gamma` |
| `0x00679dbd` | 9 | `pngrtran.c` | `_png_set_expand` (representative of the folded setter copies) |
| `0x00679fc1` | 375 | `pngrtran.c` | `_png_do_unshift` |
| `0x0067a138` | 68 | `pngrtran.c` | `_png_do_chop` |
| `0x0067a17c` | 568 | `pngrtran.c` | `_png_do_read_filler` |
| `0x0067a3b4` | 846 | `pngrtran.c` | `_png_do_gamma` |
| `0x0067a702` | 520 | `pngrtran.c` | `_png_do_expand_palette` |
| `0x0067a90a` | 850 | `pngrtran.c` | `_png_do_expand` |
| `0x0067ac5c` | 270 | `pngrtran.c` | `_png_do_dither` |
| `0x0067b073` | 275 | `pngrtran.c` | `_png_init_read_transformations` |
| `0x0067b33e` | 27 | `pngset.c` | `_png_set_gAMA` |
| `0x0067b359` | 161 | `pngset.c` | `_png_set_IHDR` |
| `0x0067b3fa` | 36 | `pngset.c` | `_png_set_PLTE` |
| `0x0067b41e` | 27 | `pngset.c` | `_png_set_sRGB` |
| `0x0067b4b9` | 40 | `pngrio.c` | `_png_read_data` |
| `0x0067b520` | 72 | `png.c` | `_png_sig_cmp` |
| `0x0067b5c0` | 24 | `png.c` | `_png_reset_crc` |
| `0x0067b5d8` | 63 | `png.c` | `_png_calculate_crc` |
| `0x0067f764` | 13 | `pngmem.c` | `_png_destroy_struct` |
| `0x0067f771` | 54 | `pngmem.c` | `_png_malloc` |
| `0x0067f7a7` | 25 | `pngmem.c` | `_png_free` |
| `0x0067f7c0` | 35 | `pngmem.c` | `_png_memcpy_check` |
| `0x0067f7e3` | 49 | `pngmem.c` | `_png_memset_check` |
| `0x0067f814` | 35 | `pngrutil.c` | `_png_get_uint_32` |
| `0x0067f837` | 26 | `pngrutil.c` | `_png_crc_read` |
| `0x0067f851` | 94 | `pngrutil.c` | `_png_crc_error` |
| `0x0067f8af` | 98 | `pngrutil.c` | `_png_check_chunk_name` |
| `0x0067fdf0` | 379 | `pngrutil.c` | `_png_read_filter_row` |
| `0x00680107` | 140 | `pngrutil.c` | `_png_crc_finish` |
| `0x00680193` | 502 | `pngrutil.c` | `_png_handle_IHDR` |
| `0x006804b3` | 74 | `pngrutil.c` | `_png_handle_IEND` |
| `0x006806f7` | 439 | `pngrutil.c` | `_png_handle_tRNS` |
| `0x006808ae` | 74 | `pngrutil.c` | `_png_handle_unknown` |
| `0x006808f8` | 548 | `pngrutil.c` | `_png_read_finish_row` |

## Linked but not matched

These addresses are reachable libpng code in the image.  They are left
unregistered with `// NOT MATCHING YET` comments and an exact reason; most
differ from stock 1.0.5 because Microsoft shrank `png_info`, simplified the
error path, or merged identical setters.  Sizes are the original index sizes.

| Address | Size | Likely function | Reason |
|---|---:|---|---|
| `0x00679151` | 30 | `_png_error` | Microsoft error reporter is 30 bytes vs 52 stock |
| `0x0067916f` | 21 | `_png_warning` | Microsoft warning path is 21 bytes vs 40 stock |
| `0x00679464` | 935 | `_png_read_row` | stock 968 bytes; read-row patch not reconstructed |
| `0x00679858` | 291 | `_png_read_destroy` | stock 317 bytes; smaller `png_info` |
| `0x0067997b` | 129 | `_png_destroy_read_struct` | stock 114 bytes; different structure layout |
| `0x00679b9a` | 103 | `_png_get_tRNS` | 3 bytes differ; Microsoft `png_info` layout |
| `0x00679dc6` | 235 | `_png_read_transform_info` | transform-info layout differs |
| `0x00679eb1` | 272 | `_png_do_unpack` | 29 bytes differ; Microsoft unpack path |
| `0x0067ad6a` | 777 | `_png_build_gamma_table` | gamma-table patch not reconstructed |
| `0x0067b186` | 440 | `_png_do_read_transformations` | transform dispatch differs |
| `0x0067b472` | 71 | `_png_set_tRNS` | 2 bytes differ; reduced `png_info` |
| `0x0067b4e1` | 63 | `_png_set_read_fn` | stock 76 bytes; stripped stdio path |
| `0x0067b568` | 83 | `_png_zalloc` | allocator wrapper differs |
| `0x0067b5bb` | 5 | `_png_zfree` | tail jump, already covered by the `src/asm` thunk at the same address |
| `0x0067b617` | 14 | `_png_info_init` / `_png_info_destroy` | `png_info` is 0x10 dwords vs 0x2e stock |
| `0x0067b625` | 38 | `_png_create_info_struct` | 1 byte differs; reduced `png_info` |
| `0x0067b64b`-`0x0067b768` | 76-250 | `pngrtran.c` transform helpers | Microsoft read-transform patch |
| `0x0067ff6b` | 412 | `_png_read_start_row` | stock 511 bytes; reduced row/transform state |
| `0x00680389` | 298 | `_png_handle_PLTE` | stock 296 bytes; 1-2 byte patch |
| `0x006804fd` | 267 | `_png_handle_gAMA` | stock 288 bytes; Microsoft chunk patch |
| `0x00680608` | 239 | `_png_handle_sRGB` | stock 264 bytes; Microsoft chunk patch |

Several other 9-byte setters (`png_set_strip_16`, `png_set_strip_alpha`,
`png_set_gray_to_rgb`, `png_set_swap_alpha`, `png_set_invert_alpha`,
`png_set_invert_mono`) are inlined or link-eliminated; the identical
`png_set_expand`/`png_set_palette_to_rgb`/`png_set_gray_1_2_4_to_8`/
`png_set_tRNS_to_alpha` bodies are folded to `0x00679dbd` and represented by
the single registered `_png_set_expand`.

## Link-eliminated modules

`find_matches.py` finds **zero** functions for `pngwrite.c`, `pngwutil.c`,
`pngwtran.c`, `pngwio.c`, `pngpread.c`, `pngvcrd.c`, `pngtest.c` and
`example.c`.  Only the read/decode side is linked: `png.c`, `pngerror.c`,
`pngget.c`, `pngmem.c`, `pngread.c`, `pngrio.c`, `pngrtran.c`, `pngrutil.c`,
`pngset.c`, `pngtrans.c`, plus `png.h`, `pngconf.h` and `pngasmrd.h`.
`zlib.h` and `zconf.h` are build-time copies of the zlib 1.1.3 headers that
`png.h` includes.

## Compiler and flags

The linked objects match **Visual C++ .NET 2002 (VC7.0) 13.00.9466** with
`/O2 /Os /G6 /GX /MT`.  Evidence:

* `png_read_info` is **exactly 371 bytes** only after the Microsoft
  `pngconf.h` subset is applied; stock defaults produce 579 bytes.
* `png_create_read_struct` is **exactly 259 bytes** only after applying the
  Microsoft 1.x-only version check and the reduced feature set; stock
  defaults produce 280 bytes.
* VC7.1 13.10.3077 and VC6 were tried; they verify fewer functions (VC7.1
  loses the pngrtran bodies, VC6 loses most of pngrutil/pngrtran).
* `/MT` is required by `pngmem.c`: `/MD` verifies 2 functions instead of 5,
  because `png_malloc`/`png_free` call the local CRT thunks.
* The same VC7.0 `/O2 /Os /G6 /MT` recipe as libjpeg is recorded per unit in
  `build/units.json`.

## Reproduce

```sh
export MW_IMAGE=/path/to/Morrowind.exe
export MW_MSVC_ROOT=/path/to/VC98
export MW_MSVC_ROOT_VC70=/path/to/VC7.0
python3 tools/build_and_match.py --only src/libpng -j 8
```

Expected line:

```
56 functions in 10 units: match 56
matched bytes: 8648
```
