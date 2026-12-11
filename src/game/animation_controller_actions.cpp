// ActorAnimationController: a frame's worth of the actor's actions.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>

void ActorAnimationController::ProcessActions(float fDeltaTime) {
    if (m_pMobileActor && !m_pMobileActor->GetActorBit(28)) {
        // paralysed
        if (m_pMobileActor->m_aiEffectAttributes[22] > 0 && !m_pMobileActor->IsDyingOrDeadAnim()) {
            m_pAnimationData->m_fMovementSpeed = 0.0f;
            m_pAnimationData->m_fWeaponSpeed = 0.0f;
            return;
        }
        if (m_pAnimationData->m_fWeaponSpeed == 0.0f)
            m_pAnimationData->m_fWeaponSpeed = m_pMobileActor->GetWeaponSpeed();
        if (m_pMobileActor) {
            switch (m_pMobileActor->m_kActionData.m_ucAnimStateAttack) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                FUN_005415f0();
                break;
            case 10:
            case 11:
                CastAnimationStateMachine();
                break;
            }
        }
        FUN_0053f2d0();
        FUN_0053fba0();
        FUN_00540a90(fDeltaTime, 0);
        FUN_0053e270();
    }
}
