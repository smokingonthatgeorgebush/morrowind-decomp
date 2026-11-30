/* Shared helpers for decompiled Morrowind code.
 *
 * Everything here must compile with Visual C++ 6.0 (pre-standard C++98):
 * no static_assert, no <cstdint>, no "for (int i...)" scoping assumptions.
 */
#ifndef MW_COMMON_H
#define MW_COMMON_H

#include <stddef.h>

typedef unsigned char  mw_u8;
typedef unsigned short mw_u16;
typedef unsigned int   mw_u32;
typedef signed char    mw_s8;
typedef signed short   mw_s16;
typedef signed int     mw_s32;

/* Compile-time layout checks. They generate no code.
 *   MW_ASSERT_SIZE(Statistic, 0xC);
 *   MW_ASSERT_OFFSET(Statistic, m_current, 0x8);
 */
#define MW_CONCAT_(a, b) a##b
#define MW_CONCAT(a, b) MW_CONCAT_(a, b)
#define MW_ASSERT_SIZE(type, size) \
    typedef char MW_CONCAT(mw_size_check_, __LINE__)[(sizeof(type) == (size)) ? 1 : -1]
#define MW_ASSERT_OFFSET(type, member, off) \
    typedef char MW_CONCAT(mw_offset_check_, __LINE__)[(offsetof(type, member) == (off)) ? 1 : -1]

#endif /* MW_COMMON_H */
