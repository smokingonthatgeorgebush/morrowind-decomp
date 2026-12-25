// MobileActor::CreateAnimationController.
#include <game/actor_animation_controller.h>
#include <game/debug.h>
#include <game/game_setting_ids.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/world_controller.h>

// Makes the controller if there is none yet, and hands it the actor and its
// model. An actor under water keeps the breath it has left.
void MobileActor::CreateAnimationController() {   // 0x005216b0
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) return;
    if (!m_pActorAnimationController) {
        if (m_cActorType == 2) m_pActorAnimationController = new PlayerAnimationController;
        else m_pActorAnimationController = new ActorAnimationController;
    }
    if (!GetAnimationAttachment()) {
        ReportError("Actor Animation problem with \"%s\".\r\nThis actor has no Animation class!\r\n", m_pReference->m_pBaseObject->GetObjectID());
    }
    m_pActorAnimationController->SetMobileActor(this);
    m_kActionData.SetFacingBeforeCombat((short)(GetFacing() * 5119.0f));
    m_pActorAnimationController->AttachModel(m_pReference->m_spSceneNode);
    if (!GetFlagUnderwater()) m_fHoldBreathTime = g_pWorldController->GetFloatGameSetting(GMST_fHoldBreathTime);
}
