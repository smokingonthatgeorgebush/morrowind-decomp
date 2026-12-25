// TES3::BodyPartManager: the parts each layer shows and the items they
// belong to.
#include <stdio.h>
#include <game/armor.h>
#include <game/body_part.h>
#include <game/body_part_manager.h>
#include <game/clothing.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_controllers.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/shadow_manager.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>

// Which of a race's body parts makes which BODY_PART_*. Pairs use the same one.
struct RaceBodyPart {
    int m_iRacePart;       // +0x00: the index for Race::GetBodyPart
    int m_iSide;           // +0x04: BODY_SIDE_*
    int m_iIndex;          // +0x08: BODY_PART_*
};
extern const RaceBodyPart g_akRaceBodyParts[20];   // 0x00789508

void BodyPartManager::RemoveEquippedLayers() {
    for (int iLayer = BODY_LAYER_CLOTHING; iLayer < BODY_LAYER_COUNT; iLayer++) {
        for (int iIndex = 0; iIndex < BODY_PART_COUNT; iIndex++) RemoveActiveBodyPart(iLayer, iIndex, true, 0);
    }
}

// The item may also be the body part itself.
ActiveBodyPart* BodyPartManager::GetActiveBodyPartForItem(BaseObject* pItem) {
    if (pItem) {
        for (int iLayer = BODY_LAYER_CLOTHING; iLayer < BODY_LAYER_COUNT; iLayer++) {
            for (int iIndex = 0; iIndex < BODY_PART_COUNT; iIndex++) {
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
        for (int iLayer = BODY_LAYER_CLOTHING; iLayer < BODY_LAYER_COUNT; iLayer++) {
            for (int iIndex = 0; iIndex < BODY_PART_COUNT; iIndex++) {
                if (m_aakActiveBodyParts[iLayer][iIndex].m_pNode == pNode) {
                    return m_aakActiveBodyParts[iLayer][iIndex].m_pItem;
                }
            }
        }
    }
    return 0;
}

NiNode* BodyPartManager::GetAttachNode(int iIndex) {
    return m_akAttachNodes[iIndex].m_pNode;
}

NiNode* BodyPartManager::GetActiveBodyPartNode(int iLayer, int iIndex) {
    return m_aakActiveBodyParts[iLayer][iIndex].m_pNode;
}

NiNode* BodyPartManager::GetActiveBodyPartBaseNode(int iLayer, int iIndex) {
    BodyPart* p = m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart;
    if (p && p != BODY_PART_HIDDEN) return p->m_spSceneNode;
    return 0;
}

void BodyPartManager::SetBodyPartByIdForItem(BaseObject* pItem, int iIndex, const char* pcBodyPartID, bool bFirstPerson) {
    NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;
    SetBodyPartForItem(pItem, iIndex, (BodyPart*)pNDD->ResolveObject(pcBodyPartID), bFirstPerson);
}

static inline ShadowManager* GetShadowManager() { return (ShadowManager*)g_pWorldController->m_pShadowManager; }

// With bSetOverride the layer also forgets the item, and gets iOverrideData for
// a body part: 0, or -1 (BODY_PART_HIDDEN).
void BodyPartManager::RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData) {   // 0x00472ea0
    NiNode* pNode = m_aakActiveBodyParts[iLayer][iIndex].m_pNode;
    if (pNode) {
        NiNode* pParent = NODE_TRANSFORM(pNode)->m_pParent;
        if (pParent) pParent->DetachChild(pNode);
        if (m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart->m_kObjectType.Get() == OBJECT_TYPE_BODY_PART) {
            m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart->ReleaseNode(m_pReference,
                g_aiAttachNodeSides[g_aiBodyPartAttachNodes[iIndex]], m_aakActiveBodyParts[iLayer][iIndex].m_iSkinned);
        } else {
            m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart->ReleaseClone((int)m_pReference);
        }
        m_aakActiveBodyParts[iLayer][iIndex].m_pNode = 0;
    }
    if (bSetOverride) {
        m_aakActiveBodyParts[iLayer][iIndex].m_pItem = 0;
        m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart = (BodyPart*)iOverrideData;
    }
    if (iLayer == BODY_LAYER_ARMOR && iIndex == BODY_PART_SHIELD) {
        // The shield no longer casts a shadow. The first person model has none.
        if (GetShadowManager() && GetShadowManager()->m_bUseRealtimeShadows && g_pWorldController->GetMobilePlayer()
            && g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference
            && g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference->GetAttachedBodyPartManager() != this) {
            GetShadowManager()->UpdateCaster(NODE_TRANSFORM(m_pRootNode)->m_pParent);
        }
    }
}

void BodyPartManager::SetRaceBodyParts(Race* pRace, int iFemale, bool bFirstPerson) {   // 0x00473080
    for (int iIndex = 0; iIndex < BODY_PART_COUNT; iIndex++) RemoveActiveBodyPart(BODY_LAYER_BASE, iIndex, true, 0);
    for (int i = 0; i < 20; i++) {
        if (m_akAttachNodes[g_aiBodyPartAttachNodes[g_akRaceBodyParts[i].m_iIndex]].m_uiFlags & ATTACH_NODE_FLAG_FOUND) {
            SetBodyPartForItem(0, g_akRaceBodyParts[i].m_iIndex,
                               pRace->GetBodyPart(iFemale, 0, g_akRaceBodyParts[i].m_iRacePart), bFirstPerson);
        }
    }
}

// Sets the phase of the controllers of everything under a node, so that a
// model's animation stands still at fPhase.
void SetControllerPhase(NiNode* pNode, float fPhase) {   // 0x004735c0
    if (fPhase != 0.0f && pNode) {
        NodeChildren* pChildren = (NodeChildren*)pNode;
        for (unsigned int i = 0; i < pChildren->GetSize(); i++) {
            NiAVObject* pChild = pChildren->GetAt(i);
            if (pChild) {
                NodeController* pController = ((ControlledObject*)pChild)->GetControllers();
                if (pController) pController->m_fPhase = -fPhase;
                if (IsKindOf(pChild, &NiNode::m_RTTI)) SetControllerPhase((NiNode*)pChild, fPhase);
            }
        }
    }
}

void BodyPartManager::SetWeaponPhase(float fPhase) {   // 0x004734e0
    m_fAnimationPhase = fPhase;
    NiNode* pWeapon = m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_WEAPON].m_pNode;
    if (pWeapon && IsKindOf(pWeapon, &NiNode::m_RTTI) && m_fAnimationPhase != 0.0f) SetControllerPhase(pWeapon, m_fAnimationPhase);
}

void BodyPartManager::SetBodyPartForItem(BaseObject* pItem, int iIndex, BodyPart* pBodyPart, bool bFirstPerson) {   // 0x00473cb0
    if (pBodyPart != BODY_PART_HIDDEN && pBodyPart) {
        if (pBodyPart->m_kObjectType.Get() != OBJECT_TYPE_BODY_PART) return;
        int iLayer = pBodyPart->m_cPartType;
        if (m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart == BODY_PART_HIDDEN) return;
        RemoveActiveBodyPart(iLayer, iIndex, true, 0);
        if (bFirstPerson) {
            switch (iIndex) {
            case BODY_PART_CHEST:
            case BODY_PART_RIGHT_HAND:
            case BODY_PART_LEFT_HAND: {
                // These have a model of their own for the first person view.
                char* pcID = g_kThreadSafeStringBuffer.Get();
                sprintf(pcID, "%s%s", pBodyPart->GetObjectID(), ".1st");
                pBodyPart = (BodyPart*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcID);
                if (!pBodyPart || pBodyPart->m_kObjectType.Get() != OBJECT_TYPE_BODY_PART) {
                    if ((iLayer == BODY_LAYER_BASE && iIndex != BODY_PART_CHEST)
                        || (iLayer == BODY_LAYER_CLOTHING && iIndex == BODY_PART_CHEST && pItem
                            && pItem->m_kObjectType.Get() == OBJECT_TYPE_CLOTHING
                            && ((Clothing*)pItem)->m_cSlot == CLOTHING_SLOT_ROBE)) {
                        ReportWarning("Missing first person body part '%s'.\r\n", pcID);
                    }
                    return;
                }
                break;
            }
            case BODY_PART_RIGHT_WRIST:
            case BODY_PART_LEFT_WRIST:
            case BODY_PART_SHIELD:
            case BODY_PART_RIGHT_FOREARM:
            case BODY_PART_LEFT_FOREARM:
            case BODY_PART_RIGHT_UPPER_ARM:
            case BODY_PART_LEFT_UPPER_ARM:
                break;
            default:
                return;
            }
        }
        m_aakActiveBodyParts[iLayer][iIndex].m_pItem = pItem;
        m_aakActiveBodyParts[iLayer][iIndex].m_pBodyPart = pBodyPart;
    } else if (pItem) {
        switch (pItem->m_kObjectType.Get()) {
        case OBJECT_TYPE_ARMOR:
            RemoveActiveBodyPart(BODY_LAYER_ARMOR, iIndex, true, -1);
        case OBJECT_TYPE_CLOTHING:
            if (((Clothing*)pItem)->m_cSlot == CLOTHING_SLOT_ROBE) RemoveActiveBodyPart(BODY_LAYER_ARMOR, iIndex, true, -1);
            RemoveActiveBodyPart(BODY_LAYER_CLOTHING, iIndex, true, -1);
        default:
            RemoveActiveBodyPart(BODY_LAYER_BASE, iIndex, true, -1);
        }
    }
}
