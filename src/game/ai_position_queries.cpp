// Sizes and places, as the AI sees them.
#include <float.h>
#include <math.h>
#include <game/ai_position.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>

float GetModelDepth(MobileObject* pMobile) {
    if (!pMobile) return 0.0f;
    Reference* pReference = pMobile->m_pReference;
    if (!pReference) return 0.0f;
    NiPoint3 kBound;
    float fMin = ((PhysicalObject*)pReference->m_pBaseObject)->GetBoundingBoxMin(&kBound)->y;
    return ((PhysicalObject*)pReference->m_pBaseObject)->GetBoundingBoxMax(&kBound)->y - fMin;
}

// NOT MATCHING YET (0x0053ba20): the original spills the z difference to the
// stack before squaring; ours keeps all three on the x87 stack (120 bytes
// against 126). Tried one expression, a NiPoint3, and an inline helper; and
// (maintenance round) the single-expression sum in the original order, z
// assigned after its declaration, the square in its own float, and a double sum.
// The original keeps x and y on the x87 stack and reads z from memory twice.
// Not a number, infinite, or absurdly far from the first point.
bool IsBadPosition(const NiPoint3* pFrom, const NiPoint3* pPoint) {
    if (_isnan(pPoint->x)) return true;
    if (!_finite(pPoint->x)) return true;
    float fX = pFrom->x - pPoint->x;
    float fY = pFrom->y - pPoint->y;
    float fZ = pFrom->z - pPoint->z;
    float fSum = fY * fY;
    fSum += fZ * fZ;
    fSum += fX * fX;
    if ((float)sqrt(fSum) > 232000000.0f) return true;
    return false;
}

Cell* GetExteriorCellAt(const NiPoint3* pPoint) {
    int iGridX = (int)pPoint->x >> 13;
    int iGridY = (int)pPoint->y >> 13;
    return g_pDataHandler->GetExteriorCellByGrid(iGridX, iGridY);
}
