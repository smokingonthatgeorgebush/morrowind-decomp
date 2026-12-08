// TES3::MobilePlayer: the light its magic effects give off.
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiNode.h>
#include <ni/NiPointLight.h>

void DetachAffectedNodes(NiLight* pLight);   // 0x004d3360

// NOT WRITTEN (0x0056b920, CreateSceneLight): it builds a NiPointLight, whose
// inline constructor would have to be declared in include/ni/.

void MobilePlayer::RemoveSceneLight() {
    if (m_pLightMagicEffectData && m_pReference) {
        DetachAffectedNodes(m_pLightMagicEffectData->m_spLight);
        if (Is3rdPerson()) {
            NiNode* pNode = m_pReference->m_spSceneNode;
            if (pNode) pNode->DetachChild(m_pLightMagicEffectData->m_spLight);
        } else {
            NiNode* pNode = m_pFirstPersonReference->m_spSceneNode;
            if (pNode) pNode->DetachChild(m_pLightMagicEffectData->m_spLight);
        }
        m_pLightMagicEffectData->m_spLight = 0;
        delete m_pLightMagicEffectData;
        m_pLightMagicEffectData = 0;
    }
}

void MobilePlayer::ReattachSceneLight(bool bKeepAttached) {
    if (m_pLightMagicEffectData) {
        if (!bKeepAttached) {
            NiNode* pNode = m_pReference->m_spSceneNode;
            if (pNode) pNode->DetachChild(m_pLightMagicEffectData->m_spLight);
        }
        NiNode* pNode = m_pReference->m_spSceneNode;
        if (pNode) pNode->AttachChild(m_pLightMagicEffectData->m_spLight, true);
    }
}
