// MobileActor: getting level with another actor in water or in the air.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/reference.h>

static inline Actor* GetActorOf(MobileActor* pMobile) { return (Actor*)pMobile->m_pReference->m_pBaseObject; }

// A swimmer aims for a third of the way up the target, a flier for two thirds.
// True when there is nothing (more) to do.
bool MobileActor::AdjustHeightToActor(MobileActor* pTarget) {   // 0x00526ac0
    bool bResult = true;
    if (m_fUnknownC4 > 0.0f) return bResult;
    if (IsDyingOrDeadAnim()) return true;
    if (!GetMovementBit(11) && !GetMovementBit(13)) return true;
    float fOffset = 0.0f;
    if (GetActorOf(this)->CanSwim()) fOffset = pTarget->m_fHeight * 0.33f;
    if (GetActorOf(this)->CanFly()) fOffset = pTarget->m_fHeight * 0.66f;
    NiPoint3 kPoint;
    kPoint = *pTarget->GetReferencePosition();
    kPoint.z += fOffset;
    if (!AdjustHeightTo(&kPoint)) bResult = false;
    return bResult;
}
