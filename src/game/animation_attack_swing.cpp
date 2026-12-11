// ActorAnimationController: holding an attack.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x00541460): ours tests the flags against bl (known to be
// 1) where the original has `test ah,1`; a conditional expression, if/else and
// inline helpers moved other code instead (193 to 199 bytes against 195).
void ActorAnimationController::UpdateAttackSwing(bool bReleased) {
    bool bMayStrike = true;
    if (m_fAttackFollowTiming < m_fMaxAttackTiming) bMayStrike = bReleased;
    if (m_pMobileActor->m_cActorType != 2 && bMayStrike) ReleaseAttackSwing();
    if (m_fStrikeWhenAttackSwingReaches != 0.0f && bMayStrike) {
        float fDeltaTime = g_pWorldController->m_fDeltaTime;
        float fTimer = fDeltaTime + m_pMobileActor->m_kActionData.m_fSwingTimer;
        if (!(fTimer / m_pMobileActor->GetWeaponSpeed() < m_fStrikeWhenAttackSwingReaches)) {
            ReleaseAttackSwing();
            return;
        }
    }
    float fDeltaTime = g_pWorldController->m_fDeltaTime;
    m_pMobileActor->m_kActionData.m_fSwingTimer += fDeltaTime;
    if (m_fMaxAttackTiming != 0.0f
        && !(m_pAnimationData->m_afTiming[1] + g_pWorldController->m_fDeltaTime < m_fMaxAttackTiming))
        m_fAttackFollowTiming = m_fMaxAttackTiming;
}
