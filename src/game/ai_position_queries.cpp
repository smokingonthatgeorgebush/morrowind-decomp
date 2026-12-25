// Sizes and places, as the AI sees them.
#include <float.h>
#include <math.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/combat_session.h>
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
// Round 186: with fY a double and the sum built with +=, z is stored as in the
// original (124 bytes); only the copies of y and the sum are still consumed early.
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

static inline float GetDistance(const NiPoint3& kFrom, const NiPoint3& kTo) {
    float fX = kFrom.x - kTo.x;
    float fY = kFrom.y - kTo.y;
    float fZ = kFrom.z - kTo.z;
    float fDistance = (float)sqrt(fZ * fZ + fY * fY + fX * fX);
    return fDistance;
}

// NOT MATCHING YET (0x0053add0): the original keeps pTarget's reference in esi
// where ours reuses edi, and GetModelDepth's point is 12 bytes lower on the
// stack (6 bytes in all). Tried the reference as an argument, one variable for
// both references, and the depths halved in a helper.
// With GetBoundingBoxMin and Max returning a NiPoint3 by value the point is right
// (4 bytes left), but Reference's two wrappers rule that out: VC6 always copies
// such a result, and they pass their own pointer on.
// Between the two models, front to back; FLT_MAX when they are in different
// interiors. Without bKeepHeight the height difference is taken off again.
float GetDistanceToActorBounds(MobileActor* pActor, MobileActor* pTarget, bool bKeepHeight) {
    if (pActor && pTarget) {
        if (!g_pDataHandler->GetCurrentCell()->IsInterior() || pActor->GetCell() == pTarget->GetCell()) {
            NiPoint3 kFrom = *pActor->GetReferencePosition();
            NiPoint3 kTo;
            kTo = *pTarget->GetReferencePosition();
            float fHeight = kFrom.z - kTo.z;
            float fDistance = GetDistance(kFrom, kTo);
            if (!bKeepHeight) fDistance -= (float)fabs(fHeight);
            fDistance -= GetModelDepth(pActor) * 0.5f;
            return fDistance - GetModelDepth(pTarget) * 0.5f;
        }
    }
    return FLT_MAX;
}

Cell* GetExteriorCellAt(const NiPoint3* pPoint) {
    int iGridX = (int)pPoint->x >> 13;
    int iGridY = (int)pPoint->y >> 13;
    return g_pDataHandler->GetExteriorCellByGrid(iGridX, iGridY);
}
