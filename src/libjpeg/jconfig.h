/* jconfig.h --- configuration for IJG libjpeg 6a under Visual C++.
 *
 * Based on the IJG 6a makefile.mc6 / Visual C settings, adjusted for a
 * 32-bit flat-model Win32 build.  Keep this file in sync with docs/libjpeg.md.
 */

#define HAVE_BOOLEAN
typedef unsigned char boolean;

#define HAVE_PROTOTYPES
#define HAVE_UNSIGNED_CHAR
#define HAVE_UNSIGNED_SHORT
/* #define void char */
/* #define const */
#undef CHAR_IS_UNSIGNED
#define HAVE_STDDEF_H
#define HAVE_STDLIB_H
#undef NEED_BSD_STRINGS
#undef NEED_SYS_TYPES_H
#undef NEED_FAR_POINTERS
#undef FAR
#define FAR
#undef NEED_SHORT_EXTERNAL_NAMES
#undef INCOMPLETE_TYPES_BROKEN

#define SHORTxSHORT_32
#define INLINE  __inline
#define NO_GETENV
#define J_SIZEOF(x) SIZEOF(x)

#ifdef JPEG_INTERNALS

#undef RIGHT_SHIFT_IS_UNSIGNED

#endif /* JPEG_INTERNALS */
