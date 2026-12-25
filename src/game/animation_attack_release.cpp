// ActorAnimationController: letting an attack go. How long it was held sets
// its strength.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/world_controller.h>

void ActorAnimationController::ReleaseAttackSwing() {
    float fDeltaTime = g_pWorldController->m_fDeltaTime;
    m_pMobileActor->m_kActionData.m_fSwingTimer += fDeltaTime;
    m_fAttackFollowTiming = -1.0f;
    m_pMobileActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_SWING_DOWN;
    if (m_fStrikeWhenAttackSwingReaches != 0.0f)
        m_pMobileActor->m_kActionData.m_fAttackSwing = m_fStrikeWhenAttackSwingReaches;
    else if (m_fStartTime != 0.0f && m_fMaxAttackTiming != 0.0f && m_fStartTime != m_fMaxAttackTiming)
        m_pMobileActor->m_kActionData.m_fAttackSwing =
            m_pMobileActor->m_kActionData.m_fSwingTimer / (m_fMaxAttackTiming - m_fStartTime);
    else
        m_pMobileActor->m_kActionData.m_fAttackSwing = 1.0f;
    if (m_pMobileActor->m_kActionData.m_fAttackSwing > 1.0f) m_pMobileActor->m_kActionData.m_fAttackSwing = 1.0f;
    m_pMobileActor->ResolveSwing();
}
