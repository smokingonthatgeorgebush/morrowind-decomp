// A point copied by a function that stays out of line.
#ifndef GAME_POINT_ARGUMENT_H
#define GAME_POINT_ARGUMENT_H

#include <ni/NiPoint3.h>

// NiPoint3's own copies are inline here, but in places the original calls the
// out-of-line one (0x0040a7e0). Declare the copy as this type there.
class PointArgument : public NiPoint3 {
public:
    PointArgument(const NiPoint3& kPoint);              // 0x0040a7e0
    PointArgument& operator=(const NiPoint3& kPoint);   // 0x0040a7e0
};

// Copies a point through the out-of-line function.
static inline void CopyPoint(NiPoint3* pTo, const NiPoint3* pFrom) { *(PointArgument*)pTo = *pFrom; }

#endif // GAME_POINT_ARGUMENT_H
