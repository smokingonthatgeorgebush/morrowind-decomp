// TES3::MobileActor: sinking when it can't move itself.
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

void MobileActor::UpdateCorpseFalling() {
    if (IsDyingOrDeadAnim() || m_aiEffectAttributes[22] > 0) {   // paralysed
        if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
        float fDeltaTime = g_pWorldController->m_fDeltaTime;
        const float* pfGravity = g_pWorldController->m_pMobManager->m_afGravity;
        NiPoint3 kFall(pfGravity[0] * fDeltaTime, pfGravity[1] * fDeltaTime, pfGravity[2] * fDeltaTime);
        UpdateConstantVelocity(kFall);
        if (!(GetActorBit(21) && m_pReference) && !IsUnderwater(64.0f)) return;
        if (m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD) return;
        g_pWorldController->m_pMobManager->RemoveMob(m_pReference);
    }
    m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
}
