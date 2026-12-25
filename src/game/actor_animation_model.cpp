// ActorAnimationController::SetModelNode.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/node_properties.h>
#include <game/reference.h>
#include <ni/NiNode.h>

// Gives the model this controller's own properties, so that its opacity can be
// changed. 0 for the actor's own.
void ActorAnimationController::SetModelNode(NiNode* pNode) {   // 0x00542150
    if (!pNode) pNode = m_pMobileActor->m_pReference->m_spSceneNode.m_pObject;
    if (pNode) {
        ((NodeProperties*)pNode)->Detach(PROPERTY_VERTEX_COLOR);
        ((NodeProperties*)pNode)->Detach(PROPERTY_ALPHA);
        ((NodeProperties*)pNode)->Detach(PROPERTY_MATERIAL);
        ((NodeProperties*)pNode)->m_kProperties.Add((NiProperty*)m_pVertexColorProperty);
        ((NodeProperties*)pNode)->m_kProperties.Add((NiProperty*)m_pAlphaProperty);
        ((NodeProperties*)pNode)->m_kProperties.Add((NiProperty*)m_pMaterialProperty);
        pNode->UpdateProperties();
    }
}
