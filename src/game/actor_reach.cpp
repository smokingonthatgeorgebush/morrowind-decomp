// Whether one actor sees another from close enough.
#include <float.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/combat_session.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/point_argument.h>

static inline bool AreInDifferentInteriors(MobileActor* pActor, MobileActor* pTarget) {
    return g_pDataHandler->GetCurrentCell()->IsInterior() && pActor->GetCell() != pTarget->GetCell();
}

// The heights are those of the eyes above the feet.
static inline bool CanSeeStanding(const NiPoint3* pFrom, MobileActor* pActor, const NiPoint3* pTo, MobileActor* pTarget) {
    float fTargetHeight = pTarget->m_fHeight;
    float fHeight = pActor->m_fHeight;
    return CanSee(pFrom, fHeight, pTo, fTargetHeight);
}

// From the shoulders to the feet.
static inline bool CanSeeFeet(const NiPoint3* pFrom, MobileActor* pActor, const NiPoint3* pTo, MobileActor* pTarget) {
    float fTargetHeight = pTarget->m_fHeight;
    float fHeight = pActor->m_fHeight;
    return CanSee(pFrom, fHeight * 0.7f, pTo, fTargetHeight * 0.05f);
}

// In combat fRange is not used: the target must be within striking range, and
// some actions need a clear line to its feet. Otherwise the gap between the two
// models must be less than fRange (0 for 128).
bool CanReachActor(MobileActor* pActor, MobileActor* pTarget, float fRange) {   // 0x0053b830
    bool bResult = false;
    bool bCanSee = false;
    if (!pActor || !pTarget) return false;
    NiPoint3 kFrom = *pActor->GetReferencePosition();
    NiPoint3 kTo = *pTarget->GetReferencePosition();
    if (pActor->GetActorBit(16)) {
        if (IsInStrikingRange(pActor, pTarget, &fRange, 0)) {
            CombatSession* pSession = pActor->m_pCombatSession;
            if (pSession) {
                if (pSession->m_iSelectedAction == COMBAT_ACTION_CAST_ON_TARGET || pSession->m_iSelectedAction == COMBAT_ACTION_MARKSMAN) {
                    bCanSee = CanSeeFeet(&kFrom, pActor, &kTo, pTarget);
                } else {
                    bCanSee = CanSeeStanding(&kFrom, pActor, &kTo, pTarget);
                }
            }
        }
    } else {
        float fMaxDistance = 128.0f;
        if (fRange != 0.0f) fMaxDistance = fRange;
        float fDistance;
        if (!AreInDifferentInteriors(pActor, pTarget)) {
            NiPoint3 kActor = *pActor->GetReferencePosition();
            PointArgument kTarget(*pTarget->GetReferencePosition());
            NiPoint3 kDelta;
            fDistance = kActor.Subtract(kDelta, kTarget).Length();
            fDistance -= GetModelDepth(pActor) * 0.5f;
            fDistance -= GetModelDepth(pTarget) * 0.5f;
        } else {
            fDistance = FLT_MAX;
        }
        if (fDistance < fMaxDistance) bCanSee = CanSeeStanding(&kFrom, pActor, &kTo, pTarget);
    }
    if (bCanSee) bResult = true;
    return bResult;
}
