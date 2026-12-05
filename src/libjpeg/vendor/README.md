# Vendor MMX sources

These files are the original Intel/D3DX MMX implementations used by the
Microsoft JPEG objects, not new CC0 code.  Their copyright and licence
notices are kept verbatim:

* `miint.c`, `piint.c`, `mcbcr.c` and `mcbcr.h` carry the Intel Corporation
  and .NET Foundation notices in their headers.
* `piint.c` has its inline-asm constants written as macros so the compiler
  encodes the immediate values used by the original object.
* They are included only for functions that cannot be reproduced from
  matching C.  The same source is used by the D3DX JPEG objects; see
  `docs/libjpeg.md` and `build/asm_sources.json`.

Do not relicense these files as CC0.  The rest of this repository's original
source remains CC0.
