// ActorAnimationController: holding an attack.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/world_controller.h>

void ActorAnimationController::UpdateAttackSwing(bool bReleased) {
    bool bMayStrike;
    if (!(m_fAttackFollowTiming < m_fMaxAttackTiming)) bMayStrike = true;
    else bMayStrike = bReleased;
    if (m_pMobileActor->m_cActorType != 2 && bMayStrike) ReleaseAttackSwing();
    if (m_fStrikeWhenAttackSwingReaches != 0.0f && bMayStrike) {
        float fDeltaTime = g_pWorldController->m_fDeltaTime;
        if (!((fDeltaTime + m_pMobileActor->m_kActionData.m_fSwingTimer) / m_pMobileActor->GetWeaponSpeed()
              < m_fStrikeWhenAttackSwingReaches)) {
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
