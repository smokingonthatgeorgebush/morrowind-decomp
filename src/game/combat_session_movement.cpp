// CombatSession: moving about and keeping the right target.
#include <game/actor_animation_controller.h>
#include <game/combat_session.h>
#include <game/util.h>
#include <game/world_controller.h>

int CombatSession::Approach(MobileActor* pActor) {
    float fRange = 0.0f;
    MobileActor* pTarget = pActor->m_kActionData.m_pTarget;
    if (!IsInStrikingRange(pActor, pTarget, &fRange, 0)) {
        fRange = GetDistanceToActorBounds(pActor, pTarget, 0);
        if (fRange > 0.0f) {
            pActor->m_usMovementFlags &= ~2;
            if (fRange <= m_fCombatDistance
                && (!pActor->GetPrevMovementBit(9) || !(fRange < m_fCombatDistance))) {
                pActor->GetAnimationController()->SetApproachSpeed(fRange - m_fCombatDistance);
                pActor->m_usMovementFlags = (pActor->m_usMovementFlags & ~0x200) | 0x101;
                return 1;
            }
            pActor->m_usMovementFlags |= 0x201;
            return 1;
        }
    } else if ((pActor->m_usPrevMovementFlags & 1) && fRange > 64.0f) {
        pActor->m_usMovementFlags |= 0x201;
    }
    return 1;
}

int CombatSession::Dodge(MobileActor* pActor) {
    if (pActor->m_cActorType == 0 && !pActor->IsBipedCreature()) return 1;
    MobileActor* pTarget = pActor->m_kActionData.m_pTarget;
    float fRange = 0.0f;
    if (IsInStrikingRange(pTarget, pActor, &fRange, 0)) {
        if (pActor->m_cUnknown226) {
            if (pActor->GetPrevMovementBit(2) || pActor->GetPrevMovementBit(3))
                pActor->ClearMovementFlags();
            return 0;
        }
        int iRoll = TES3_Rand(0) % 100;
        if (iRoll > 20) {
            if (pActor->GetPrevMovementBit(2)) {
                pActor->m_usMovementFlags |= 0x104;
                return 1;
            }
            if (pActor->GetPrevMovementBit(3)) {
                pActor->m_usMovementFlags |= 0x108;
                return 1;
            }
            if (iRoll > 96) {
                pActor->m_usMovementFlags |= 0x100;
                if (iRoll > 98) pActor->m_usMovementFlags |= 4;
                else pActor->m_usMovementFlags |= 8;
            }
        }
    }
    return 1;
}

int CombatSession::Aim(MobileActor* pActor) {
    MobileActor* pTarget = pActor->m_kActionData.m_pTarget;
    float fRange = 0.0f;
    if (IsInStrikingRange(pActor, pTarget, &fRange, 0)) pActor->m_fUnknownC4 = 0.0f;
    if (pActor->m_fUnknownC4 <= 0.0f) {
        pActor->GetAnimationController()->FaceActor(pTarget, false);
    }
    return 1;
}

int CombatSession::CheckVerticalReach(MobileActor* pActor) {
    MobileActor* pTarget = pActor->m_kActionData.m_pTarget;
    if ((pActor->GetMovementSwimming() && pTarget->GetMovementSwimming()) || pActor->GetMovementBit(13)) {
        float fRange = 0.0f;
        if (!IsInStrikingRange(pActor, pTarget, &fRange, 0) && !pActor->m_cUnknown226) {
            if (pActor->m_fUnknownC4 <= 0.0f) {
                float fHeight = GetHeightDifference(pActor->GetReferencePosition(), pTarget->GetReferencePosition());
                if (pActor->AdjustHeightToActor(pTarget) || !(fRange - fHeight < fHeight)) return 1;
            }
            return 0;
        }
    }
    return 1;
}

int CombatSession::PickNearestTarget(MobileActor* pActor) {
    float fBest = 4000.0f;
    pActor->m_kActionData.SetTarget(0, 0);
    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
    IteratedList* pList = pActor->GetTargetActorList();
    IteratedList::Node* pCursor = pList->m_pCursor;
    IteratedList::Node* p = pList->GetFirst();
    NiPoint3 kPosition = *pActor->GetReferencePosition();
    for (; p; p = pList->GetNext()) {
        MobileActor* pOther = (MobileActor*)p->m_pData;
        float fDistance = GetPointDistance(&kPosition, pOther->GetReferencePosition());
        if (pOther == pPlayer) fDistance -= m_fCombatDistance;
        if (fDistance <= fBest && pActor->IsValidCombatTarget(pOther, true)) {
            fBest = fDistance;
            pActor->m_kActionData.SetTarget(pOther, 0);
        }
    }
    pList->m_pCursor = pCursor;
    return pActor->m_kActionData.m_pTarget != 0;
}
