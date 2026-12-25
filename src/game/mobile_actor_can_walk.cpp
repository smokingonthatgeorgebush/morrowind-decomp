// MobileActor::CanWalkAt.
#include <game/actor.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/ai_position.h>
#include <game/mobile.h>
#include <game/reference.h>

static inline bool IsZeroPoint(const NiPoint3& kPoint) {
    return kPoint.x == NiPoint3::ZERO.x && kPoint.y == NiPoint3::ZERO.y && kPoint.z == NiPoint3::ZERO.z;
}

bool MobileActor::CanWalkAt(const NiPoint3* pPoint) {
    bool bResult = true;
    if (IsZeroPoint(*pPoint)) return bResult;
    const NiPoint3* pHere = GetReferencePosition();
    NiPoint3 kDelta;
    kDelta.x = pPoint->x - pHere->x;
    kDelta.y = pPoint->y - pHere->y;
    kDelta.z = pPoint->z - pHere->z;
    if (IsZeroPoint(kDelta)) return true;
    if (GetActorBit(1)) return false;
    // One that cannot swim only wades to a quarter of its height.
    if (!((Actor*)m_pReference->m_pBaseObject)->CanSwim() && IsUnderWaterLevel(pPoint)) {
        float fHeight = m_fHeight;
        if (GetWaterDepthAt(pPoint) > fHeight * 0.25f) return false;
    }
    // Bits 13 flying, 11 swimming, 14 falling.
    if (!GetMovementBit(13) && !GetMovementBit(11)) {
        if (GetMovementBit(14)) return true;
        if (m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE) return true;
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED && iState != AI_BEHAVIOR_PURSUE) {
            AIPackage* pPackage = m_pAIPlanner->GetActivePackage();
            if (pPackage && !pPackage->m_bDone && pPackage->m_cUnknown04) return true;
        }
    }
    if (!HasFloorAt(pPoint)) bResult = false;
    return bResult;
}
