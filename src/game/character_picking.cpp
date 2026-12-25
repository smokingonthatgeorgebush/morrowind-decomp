// WorldControllerRenderTarget: finding the body part under the mouse in the
// inventory picture.
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_properties.h>
#include <game/reference.h>
#include <game/render_target.h>

enum { BODY_PART_COUNT = 27, LAYER_CLOTHING = 1, LAYER_ARMOR = 2 };

// The part shown in the armour layer, or else the clothing layer.
static inline NiNode* GetShownPart(BodyPartManager* pParts, int iPart) {
    NiNode* pNode = AsNode(pParts->GetActiveBodyPartNode(LAYER_ARMOR, iPart));
    if (!pNode) pNode = AsNode(pParts->GetActiveBodyPartNode(LAYER_CLOTHING, iPart));
    return pNode;
}

// Gives each part its number as alpha, to be drawn as it is.
void WorldControllerRenderTarget::BeginPicking() {   // 0x00430130
    BodyPartManager* pParts = (BodyPartManager*)g_pWorldController->GetMobilePlayer()->m_pReference->GetAttachedBodyPartManager();
    for (int iPart = 0; iPart < BODY_PART_COUNT; iPart++) {
        NiNode* pNode = GetShownPart(pParts, iPart);
        if (pNode) {
            SetPickAlpha(pNode, iPart * (1.0f / 256.0f));
            NODE_PROPERTIES(pNode)->AttachProperty(m_spPickAlpha);
            NODE_PROPERTIES(pNode)->AttachProperty(m_spPickVertexColor);
            pNode->UpdateProperties();
        }
    }
}

void WorldControllerRenderTarget::EndPicking() {   // 0x00430540
    BodyPartManager* pParts = (BodyPartManager*)g_pWorldController->GetMobilePlayer()->m_pReference->GetAttachedBodyPartManager();
    for (int iPart = 0; iPart < BODY_PART_COUNT; iPart++) {
        NiNode* pNode = GetShownPart(pParts, iPart);
        if (pNode) {
            NODE_PROPERTIES(pNode)->DetachProperty(m_spPickAlpha);
            NODE_PROPERTIES(pNode)->DetachProperty(m_spPickVertexColor);
            RestoreProperties(pNode);
            pNode->UpdateProperties();
        }
    }
}

// The position is from 0 to 1, the row first. Quirk: rows are scaled by the
// width and columns by the height, which only works for a square picture.
short WorldControllerRenderTarget::GetPickedPart(float fY, float fX) {   // 0x00430890
    unsigned short usRow = (unsigned short)(m_iWidth * fY);
    unsigned short usColumn = (unsigned short)(m_iHeight * fX);
    return m_pucPickPixels[usRow * m_iWidth + usColumn];
}
