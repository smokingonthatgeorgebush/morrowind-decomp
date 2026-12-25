// PlayerAnimationController::SyncRotation and actor opacity.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/node_rotation.h>
#include <game/reference.h>
#include <game/render_properties.h>
#include <game/world_controller.h>
#include <ni/NiMaterialProperty.h>
#include <ni/NiNode.h>

// The local rotation of a node.
static inline NiMatrix3* LocalRotation(NiNode* pNode) {
    return (NiMatrix3*)&((NodeRotationView*)pNode)->m_pLocalRotation;
}

static inline Reference* GetMobileReference(MobileActor* pMobile) {
    return pMobile->m_pReference;
}

void PlayerAnimationController::SyncRotation() {
    UpdateRotation();
    if (m_iVanityCameraEnabled && m_iUnknownFC) return;
    NiMatrix3 kRotation(m_kRotation);
    kRotation = GetMobileReference(m_pMobileActor)->GetAdjustedRotation(m_kRotation, 1);
    kRotation = kRotation * m_kUnknown70;
    LocalRotation(g_pWorldController->m_kWorldCamera.m_spCameraRoot)->Assign(kRotation);
    LocalRotation(g_pWorldController->m_kShadowCamera.m_spCameraRoot)->Assign(kRotation);
    if (m_pMobileActor->IsNotKnockedDownOrOut()) {
        LocalRotation(g_pWorldController->m_kArmCamera.m_spCameraRoot)->Assign(kRotation);
    }
}

// At full opacity the vertex colours count; below, the material's alpha does.
void ActorAnimationController::SetOpacity(float fOpacity) {   // 0x00542030
    if (!GetMaterial() || GetMaterial()->m_fAlpha == fOpacity) return;
    if (fOpacity >= 1.0f) {
        SetNodeAlpha(m_pMobileActor->m_pReference->m_spSceneNode, fOpacity);
        AlphaProperty* pAlpha = (AlphaProperty*)m_spAlphaProperty.m_pObject;
        if (pAlpha) pAlpha->SetBlending(false);
        VertexColorProperty* pVertexColor = (VertexColorProperty*)m_spVertexColorProperty.m_pObject;
        if (pVertexColor) pVertexColor->SetSourceMode(VertexColorProperty::SOURCE_AMBIENT_DIFFUSE);
    } else {
        AlphaProperty* pAlpha = (AlphaProperty*)m_spAlphaProperty.m_pObject;
        if (pAlpha) pAlpha->SetBlending(true);
        VertexColorProperty* pVertexColor = (VertexColorProperty*)m_spVertexColorProperty.m_pObject;
        if (pVertexColor) pVertexColor->SetSourceMode(VertexColorProperty::SOURCE_IGNORE);
        if (fOpacity < 0.0f) fOpacity = 0.0f;
        SetNodeAlpha(m_pMobileActor->m_pReference->m_spSceneNode, fOpacity);
        if (m_pMobileActor == g_pWorldController->GetMobilePlayer()) {
            SetNodeAlpha(((MobilePlayer*)m_pMobileActor)->m_pFirstPersonReference->m_spSceneNode, fOpacity);
        }
    }
    ((MaterialProperty*)m_spMaterialProperty.m_pObject)->SetAlpha(fOpacity);
}
