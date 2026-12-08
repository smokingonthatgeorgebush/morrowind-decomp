// ActorAnimationController's rotation virtuals.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/node_rotation.h>
#include <game/reference.h>
#include <ni/NiNode.h>

void ActorAnimationController::UpdateRotation() {
    m_kRotation = *((NodeRotationView*)m_pMobileActor->m_pReference->GetSceneGraphNode())->m_pLocalRotation;
}

NiMatrix3 ActorAnimationController::GetRotation() {
    return m_kRotation;
}
