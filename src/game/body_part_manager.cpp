// TES3::BodyPartManager: the parts each layer shows and the items they
// belong to.
#include <game/body_part.h>
#include <game/body_part_manager.h>
#include <game/data_handler.h>

void BodyPartManager::RemoveEquippedLayers() {
    for (int iLayer = 1; iLayer < 3; iLayer++) {
        for (int iIndex = 0; iIndex < 27; iIndex++) RemoveActiveBodyPart(iLayer, iIndex, true, 0);
    }
}

// The item may also be the body part itself.
ActiveBodyPart* BodyPartManager::GetActiveBodyPartForItem(BaseObject* pItem) {
    if (pItem) {
        for (int iLayer = 1; iLayer < 3; iLayer++) {
            for (int iIndex = 0; iIndex < 27; iIndex++) {
                if (m_aakActiveBodyParts[iLayer][iIndex].m_pItem == pItem || m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart == pItem) {
                    return &m_aakActiveBodyParts[iLayer][iIndex];
                }
            }
        }
    }
    return 0;
}

BaseObject* BodyPartManager::GetItemForNode(NiNode* pNode) {
    if (pNode) {
        for (int iLayer = 1; iLayer < 3; iLayer++) {
            for (int iIndex = 0; iIndex < 27; iIndex++) {
                if (m_aakActiveBodyParts[iLayer][iIndex].m_spNode == pNode) {
                    return m_aakActiveBodyParts[iLayer][iIndex].m_pItem;
                }
            }
        }
    }
    return 0;
}

NiNode* BodyPartManager::GetAttachNode(int iIndex) {
    return m_akAttachNodes[iIndex + 1].m_spNode;
}

NiNode* BodyPartManager::GetActiveBodyPartNode(int iLayer, int iIndex) {
    return m_aakActiveBodyParts[iLayer][iIndex].m_spNode;
}

NiNode* BodyPartManager::GetActiveBodyPartBaseNode(int iLayer, int iIndex) {
    BodyPart* p = m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart;
    if (p && p != (BodyPart*)-1) return p->m_spSceneNode;
    return 0;
}

void BodyPartManager::SetBodyPartByIdForItem(BaseObject* pItem, int iIndex, const char* pcBodyPartID, bool bFirstPerson) {
    NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;
    SetBodyPartForItem(pItem, iIndex, (BodyPart*)pNDD->ResolveObject(pcBodyPartID), bFirstPerson);
}
