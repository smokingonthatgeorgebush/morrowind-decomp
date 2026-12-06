# Vendor MMX sources

These files are the Intel/D3DX MMX/Pentium JPEG sources used by Microsoft's
JPEG objects, not new CC0 code.  Their copyright and licence notices are kept
verbatim.

## Provenance

They come from the **nanoFramework `nf-interpreter`** repository, which is a
.NET Foundation project.  A commonly assumed upstream, `dotnet/wpf`, does
**not** contain these files: an authenticated GitHub code search for
`midct8x8llm` and `MYCbCr2RGB` finds no such file in `dotnet/wpf` on any
branch.  The `nf-interpreter` copies are byte-identical to these files apart
from the local changes listed below.

| Local file | Upstream path |
|---|---|
| `miint.c` | `src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/miint.c` |
| `piint.c` | `src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/piint.c` |
| `mcbcr.c` | `src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/mcbcr.c` |
| `mcbcr.h` | `src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/mcbcr.h` |

* Repository: <https://github.com/nanoframework/nf-interpreter>
* Commit: `bdf2f35da8af65493b6db1a06577b9bb35e4cd0f`
  (2020-10-14, "Graphics ready for merge (#1721)")
* Commit URL:
  <https://github.com/nanoframework/nf-interpreter/commit/bdf2f35da8af65493b6db1a06577b9bb35e4cd0f>
* Raw file URL pattern:
  `https://raw.githubusercontent.com/nanoframework/nf-interpreter/bdf2f35da8af65493b6db1a06577b9bb35e4cd0f/src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/<name>`

Those are the only commits that touch the four paths, so the commit above is
the exact revision of every file.

## Licence

`nf-interpreter` is MIT-licensed (Copyright (c) .NET Foundation and
Contributors).  [`LICENSE.TXT`](LICENSE.TXT) is a verbatim copy of the
upstream `LICENSE` at that commit.  The Intel Corporation notices in each
file header are retained.  These files are **not** CC0.

## Local changes

Only two kinds of change were made; everything else is byte-identical to the
upstream files.

1. The local includes point one directory up (`../jinclude.h`, `../jpeglib.h`,
   `../jdct.h`) because these files live in `src/libjpeg/vendor/`.
2. In `piint.c`, the IDCT constants are `#define` macros instead of
   `static const CLR_INT32` variables.  This forces VC7.0 to encode them as
   immediate `imul` operands, matching the original object.

```diff
--- upstream/src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/miint.c
+++ src/libjpeg/vendor/miint.c
@@ -25,9 +25,9 @@

 #define JPEG_INTERNALS
-#include "jinclude.h"
-#include "jpeglib.h"
-#include "jdct.h"      /* Private declarations for DCT subsystem */
+#include "../jinclude.h"
+#include "../jpeglib.h"
+#include "../jdct.h"      /* Private declarations for DCT subsystem */

 #ifdef DCT_ISLOW_SUPPORTED
 #ifdef JPEG_MMX_SUPPORTED
--- upstream/src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/piint.c
+++ src/libjpeg/vendor/piint.c
@@ -25,9 +25,9 @@

 #define JPEG_INTERNALS
-#include "jinclude.h"
-#include "jpeglib.h"
-#include "jdct.h"      /* Private declarations for DCT subsystem */
+#include "../jinclude.h"
+#include "../jpeglib.h"
+#include "../jdct.h"      /* Private declarations for DCT subsystem */

 #ifdef DCT_ISLOW_SUPPORTED
 #ifdef JPEG_X86_SUPPORTED
@@ -54,22 +54,22 @@
 /* Define the constants for the case BITS_IN_JSAMPLE = 8 */


-static const CLR_INT32 const_0_2986 = 0x0000098E;
-static const CLR_INT32 const_0_3901 = 0x0fffff384;
-static const CLR_INT32 const_0_54119 = 0x00001151;
-static const CLR_INT32 const_0_7653 = 0x0000187E;
-static const CLR_INT32 const_0_899 = 0x0ffffe333;
-static const CLR_INT32 const_1_175 = 0x000025a1;
-static const CLR_INT32 const_1_501 = 0x0000300b;
-static const CLR_INT32 const_1_8477 = 0x0ffffc4df;
-static const CLR_INT32 const_1_961 = 0x0ffffc13b;
-static const CLR_INT32 const_2_053 = 0x000041b3;
-static const CLR_INT32 const_2_562 = 0x0ffffadfd;
-static const CLR_INT32 const_3_072 = 0x00006254;
-
-static const CLR_INT32 const_round = 0x00000400;
-static const CLR_INT32 const_round_row = 0x00020000;
-static const CLR_INT32 const_mask = 0x000003ff;
+#define const_0_2986 0x0000098E
+#define const_0_3901 0x0fffff384
+#define const_0_54119 0x00001151
+#define const_0_7653 0x0000187E
+#define const_0_899 0x0ffffe333
+#define const_1_175 0x000025a1
+#define const_1_501 0x0000300b
+#define const_1_8477 0x0ffffc4df
+#define const_1_961 0x0ffffc13b
+#define const_2_053 0x000041b3
+#define const_2_562 0x0ffffadfd
+#define const_3_072 0x00006254
+
+#define const_round 0x00000400
+#define const_round_row 0x00020000
+#define const_mask 0x000003ff


 /*
--- upstream/src/nanoFramework.Graphics/Graphics/Core/Support/Jpeg/mcbcr.c
+++ src/libjpeg/vendor/mcbcr.c
@@ -6,8 +6,8 @@
 /* YCbCr to RGB convertion API from Intel.  Does ITU-R 601-1 convertion. */

 #define JPEG_INTERNALS
-#include "jinclude.h"
-#include "jpeglib.h"
+#include "../jinclude.h"
+#include "../jpeglib.h"

 #ifdef JPEG_MMX_SUPPORTED
 #include "mcbcr.h"
```

`mcbcr.h` is unchanged.  The local files' SHA-256 hashes are:

| File | Upstream SHA-256 | Local SHA-256 |
|---|---|---|
| `miint.c` | `410cf0d7b9598461aa02c975c496ccd3acfc4db5966cba59458edeb7b868bd7c` | `058ee1eb5385d0d9de644f21b8bd840dcae66b62dd0abc18a3dcf06c07f641d8` |
| `piint.c` | `a33ab97c364331d80097a316f3cd56cf404edb07a678a0211706f95798a73ffb` | `b8b6cb3c4602781cfe7385fb9c888402f03e7161cc471de82afa7e8aef345868` |
| `mcbcr.c` | `a0402e6247346ff603ff5ac54f58df50dd86dc0fad67fb631b7de7a3eeca4127` | `f84dac677d91ffdef1d3205835a3ac15e9b505c3ab3f7d6a8e7efad38ce42989` |
| `mcbcr.h` | `11e1446870f05a84db0145d3f1b42185fdc5f0915dee0d6bcb0617aa703ec0f2` | `11e1446870f05a84db0145d3f1b42185fdc5f0915dee0d6bcb0617aa703ec0f2` |

They are included only for functions that cannot be reproduced from matching
C.  The same source is used by the D3DX JPEG objects; see `docs/libjpeg.md`
and `build/asm_sources.json`.

Do not relicense these files as CC0.  The rest of this repository's original
source remains CC0.
