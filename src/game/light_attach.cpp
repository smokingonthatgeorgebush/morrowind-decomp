// Lights: what a light reaches.
#include <game/light.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiLight.h>
#include <ni/NiNode.h>

void Light::AttachToCell(NiLight* pLight, Cell* pCell, int iUnknown) {   // 0x004d2bf0
    AttachLightToCell(pLight, pCell, m_iRadius, m_uiFlags, iUnknown);
}

void AttachLightToReference(NiLight* pLight, Reference* pReference, int iRadius, unsigned char ucFlags, int iUnknown) {   // 0x004d32f0
    if (!pLight || !pReference) return;
    if (g_pWorldController->m_pMenuController && (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_LIGHTING_UPDATE_DISABLED)) return;
    NiNode* pNode = pReference->m_spSceneNode;
    if (!pNode) return;
    if (!(ucFlags & 1)) {
        int iType = pReference->m_pBaseObject->m_kObjectType.Get();
        if (iType == OBJECT_TYPE_CREATURE || iType == OBJECT_TYPE_NPC) return;
    }
    AttachLightToNodes(pLight, pNode, iRadius, ucFlags, 0, iUnknown);
}
