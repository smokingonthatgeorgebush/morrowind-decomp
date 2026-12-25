// TES3::PlayerAnimationController: its overrides of the animation controller.
#include <game/actor_animation_controller.h>
#include <game/animation_data.h>
#include <game/mobile.h>
#include <game/reference.h>

void PlayerAnimationController::ResetCamera() {
    m_bIs3rdPerson = false;
    m_ucSwitchPOVMode = 0;
    m_bAllowVerticalAirControl = false;
    *(NiPoint3*)m_afCameraOffset = NiPoint3::ZERO;
    m_pFirstPersonHeadCameraNode = 0;
    m_iVanityCameraEnabled = 0;
    m_iUnknownFC = 0;
    m_iUnknownF4 = 0;
    m_bUnknownF0 = false;
    m_iUnknownF8 = 140;
}

// In the third person the sounds follow the first-person reference's twin.
void PlayerAnimationController::UpdatePlayerSounds() {
    UpdateSounds();
    MobilePlayer* pPlayer = (MobilePlayer*)m_pMobileActor;
    Reference* pReference = m_bIs3rdPerson ? pPlayer->m_pFirstPersonReference : pPlayer->m_pReference;
    AnimationData* pData = pReference->GetAttachedAnimationData();
    if (pData) pData->UpdateTextKeys(0);
}

void PlayerAnimationController::SetPlayerModelNode(NiNode* pNode) {
    SetModelNode(pNode);
    SetModelNode(((MobilePlayer*)m_pMobileActor)->m_pFirstPersonReference->m_spSceneNode);
}

// A paralyzed player who is still standing holds the current pose.
void PlayerAnimationController::ProcessPlayerActions(float fDeltaTime) {
    if (m_pMobileActor && m_pMobileActor->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] > 0
        && m_pMobileActor->m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD
        && m_pMobileActor->m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DYING
        && m_pMobileActor->IsNotKnockedDownOrOut()
        && m_pMobileActor->m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_KNOCKED_DOWN) {
        m_pAnimationData->m_fMovementSpeed = 0.0f;
        m_pAnimationData->m_fWeaponSpeed = 0.0f;
        return;
    }
    UpdateCameraMode();
    ((MobilePlayer*)m_pMobileActor)->UpdateCrosshairTarget();
    ProcessActions(fDeltaTime);
}
