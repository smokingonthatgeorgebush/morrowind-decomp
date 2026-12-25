// TES3::ActorAnimationController: an actor's animation state machines.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <ni/NiMaterialProperty.h>

void ActorAnimationController::CastAnimationStateMachine() {
    MobileActor* pActor = m_pMobileActor;
    AnimationData* pData = m_pAnimationData;
    float fTiming = pData->m_afTiming[1];
    m_fAttackFollowTiming = -1.0f;
    switch (pActor->m_kActionData.m_ucAnimStateAttack) {
    case 10:
        {
            float fDeltaTime = g_pWorldController->m_fDeltaTime;
            if (fDeltaTime + fTiming >= m_fHitTiming) pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_CASTING_FOLLOW;
        }
        break;
    case 11:
        if (pData->m_acCurrentAnimGroup[1] != (signed char)m_ucAttackAnimGroup) {
            m_ucAttackAnimGroup = 0xFF;
            pActor->m_kActionData.m_fSwingTimer = 0.0f;
            m_pMobileActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
            m_pMobileActor->m_kActionData.m_ucPhysicalAttackType = 0;
        }
        break;
    }
}

float ActorAnimationController::GetOpacity() {
    if (m_pMaterialProperty) return m_pMaterialProperty->m_fAlpha;
    return 1.0f;
}
