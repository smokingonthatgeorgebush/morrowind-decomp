// TES3::ActorAnimationController: an actor's animation state machines.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <ni/NiMaterialProperty.h>

// NOT MATCHING YET (0x00541c30): in case 10 the original keeps the timing on
// the x87 stack and adds the frame time to it (fadd st,st(1)).
void ActorAnimationController::CastAnimationStateMachine() {
    MobileActor* pActor = m_pMobileActor;
    AnimationData* pData = m_pAnimationData;
    float fTiming = pData->m_afTiming[1];
    m_fAttackFollowTiming = -1.0f;
    switch (pActor->m_kActionData.m_ucAnimStateAttack) {
    case 10:
        if (g_pWorldController->m_fDeltaTime + fTiming >= m_fHitTiming) pActor->m_kActionData.m_ucAnimStateAttack = 11;
        break;
    case 11:
        if (pData->m_acCurrentAnimGroup[1] != m_cAnimGroupUnknown) {
            m_cAnimGroupUnknown = -1;
            pActor->m_kActionData.m_fSwingTimer = 0.0f;
            m_pMobileActor->m_kActionData.m_ucAnimStateAttack = 0;
            m_pMobileActor->m_kActionData.m_ucPhysicalAttackType = 0;
        }
        break;
    }
}

float ActorAnimationController::GetOpacity() {
    if (m_pMaterialProperty) return m_pMaterialProperty->m_fAlpha;
    return 1.0f;
}
