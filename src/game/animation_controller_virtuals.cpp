// ActorAnimationController's rotation virtuals.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiNode.h>

void ActorAnimationController::UpdateRotation() {
    m_kRotation = **(NiMatrix3**)((char*)m_pMobileActor->m_pReference->GetSceneGraphNode() + 0x2C);
}

NiMatrix3 ActorAnimationController::GetRotation() {
    return m_kRotation;
}
