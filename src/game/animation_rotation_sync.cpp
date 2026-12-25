// PlayerAnimationController::SyncRotation and actor opacity.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/node_rotation.h>
#include <game/reference.h>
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

// The alpha and vertex colour properties, as far as used here.
struct AlphaPropertyFlags {
    char m_pad00[0x14];
    unsigned short m_usFlags;     // +0x14
    char m_pad16[2];
    int m_iUnknown18;             // +0x18
};

static inline void SetMaterialAlpha(NiMaterialProperty* pMaterial, float fAlpha) {
    pMaterial->m_usFlags |= 1;
    pMaterial->m_fAlpha = fAlpha;
}

// NOT MATCHING YET (0x00542030): the original saves ebx and edi before the
// 1.0 test, for both branches; VC6 saves ours in the second branch only (6
// bytes).
void ActorAnimationController::SetOpacity(float fOpacity) {
    if (!GetMaterial() || GetMaterial()->m_fAlpha == fOpacity) return;
    AlphaPropertyFlags* pAlpha;
    AlphaPropertyFlags* pVertexColor;
    if (fOpacity >= 1.0f) {
        SetNodeAlpha(m_pMobileActor->m_pReference->m_spSceneNode, fOpacity);
        pAlpha = (AlphaPropertyFlags*)m_spAlphaProperty.m_pObject;
        if (pAlpha) pAlpha->m_usFlags &= ~1;
        pVertexColor = (AlphaPropertyFlags*)m_spVertexColorProperty.m_pObject;
        if (pVertexColor) pVertexColor->m_iUnknown18 = 2;
        SetMaterialAlpha(GetMaterial(), fOpacity);
    } else {
        pAlpha = (AlphaPropertyFlags*)m_spAlphaProperty.m_pObject;
        if (pAlpha) pAlpha->m_usFlags |= 1;
        pVertexColor = (AlphaPropertyFlags*)m_spVertexColorProperty.m_pObject;
        if (pVertexColor) pVertexColor->m_iUnknown18 = 0;
        if (fOpacity < 0.0f) fOpacity = 0.0f;
        SetNodeAlpha(m_pMobileActor->m_pReference->m_spSceneNode, fOpacity);
        if (m_pMobileActor == g_pWorldController->GetMobilePlayer()) {
            SetNodeAlpha(((MobilePlayer*)m_pMobileActor)->m_pFirstPersonReference->m_spSceneNode, fOpacity);
        }
        SetMaterialAlpha(GetMaterial(), fOpacity);
    }
}
