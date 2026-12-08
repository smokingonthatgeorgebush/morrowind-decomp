// Distances used by the combat code.
#include <game/combat_session.h>
#include <ni/NiPoint3.h>
#include <math.h>

float GetPointDistance(const NiPoint3* pFirst, const NiPoint3* pSecond) {
    float fX = pFirst->x - pSecond->x;
    float fY = pFirst->y - pSecond->y;
    float fZ = pFirst->z - pSecond->z;
    float fSum = fZ * fZ;
    fSum += fX * fX;
    fSum += fY * fY;
    return (float)sqrt(fSum);
}

float GetHeightDifference(const NiPoint3* pFirst, const NiPoint3* pSecond) {
    return (float)fabs(pFirst->z - pSecond->z);
}
