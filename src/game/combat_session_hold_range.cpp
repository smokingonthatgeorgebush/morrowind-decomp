// CombatSession: keeping the target just within reach.
#include <game/ai_position.h>
#include <game/combat_session.h>
#include <game/game_setting_ids.h>
#include <game/mobile.h>
#include <game/world_controller.h>

// Moves in while the target is out of reach and backs away when it is closer
// than its own reach. An actor that something blocks stops for good.
int CombatSession::HoldRange(MobileActor* pActor) {   // 0x00549a40
    float fRange = 0.0f;
    MobileActor* pTarget = pActor->m_kActionData.m_pTarget;
    if (!IsInStrikingRange(pActor, pTarget, &fRange, 0)) {
        Approach(pActor);
        return 1;
    }
    if (!IsUnderWaterLevel(pActor->GetReferencePosition())) {
        if (!m_bUnknown04 && !pActor->m_cUnknown226 && !pActor->m_sUnknown24) {
            float fCombatDistance = g_pWorldController->GetFloatGameSetting(GMST_fCombatDistance);
            float fReach = pTarget->GetAttackReach();
            if (fReach < fCombatDistance) fReach *= fCombatDistance;
            if (fReach >= 1000.0f) return 1;
            // The second test never passes: the range is not below the reach here.
            if (fRange < fReach || (pActor->GetPrevMovementBit(9) && fReach * 0.8f > fRange)) {
                pActor->m_usMovementFlags = (pActor->m_usMovementFlags & ~1) | 0x202;
            }
            return 1;
        }
        m_bUnknown04 = true;
        if (!pActor->GetActorBit(9)) pActor->SetInstantVelocity(NiPoint3::ZERO);
        pActor->ClearMovementFlags();
    }
    return 0;
}
