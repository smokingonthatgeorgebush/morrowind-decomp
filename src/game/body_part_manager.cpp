// TES3::BodyPartManager: the parts each layer shows and the items they
// belong to.
#include <stdio.h>
#include <game/animation_data.h>
#include <game/armor.h>
#include <game/audio_controller.h>
#include <game/body_part.h>
#include <game/body_part_manager.h>
#include <game/clothing.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_controllers.h>
#include <game/node_properties.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/shadow_manager.h>
#include <game/skill.h>
#include <game/string_buffer.h>
#include <game/weapon.h>
#include <game/world_controller.h>

// Which of a race's body parts makes which BODY_PART_*. Pairs use the same one.
struct RaceBodyPart {
    int m_iRacePart;       // +0x00: the index for Race::GetBodyPart
    int m_iSide;           // +0x04: BODY_SIDE_*
    int m_iIndex;          // +0x08: BODY_PART_*
};
extern const RaceBodyPart g_akRaceBodyParts[20];   // 0x00789508

BodyPartManager::~BodyPartManager() {   // 0x00472b40
    for (int iLayer = 0; iLayer < BODY_LAYER_COUNT; iLayer++) {
        for (int iIndex = 0; iIndex < BODY_PART_COUNT; iIndex++) RemoveActiveBodyPart(iLayer, iIndex, true, 0);
    }
}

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
        if (g_pWorldController->m_pShadowManager && g_pWorldController->m_pShadowManager->m_bUseRealtimeShadows && g_pWorldController->GetMobilePlayer()
            && g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference
            && g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference->GetAttachedBodyPartManager() != this) {
            g_pWorldController->m_pShadowManager->UpdateCaster(NODE_TRANSFORM(m_pRootNode)->m_pParent);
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
                if (((KindOfObject*)pChild)->IsKindOf(&NiNode::m_RTTI)) SetControllerPhase((NiNode*)pChild, fPhase);
            }
        }
    }
}

static inline BodyPartManager* GetFirstPersonBodyParts() {
    return (BodyPartManager*)g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference->GetAttachedBodyPartManager();
}

// Places a model on an attach node.
static inline void AttachToBone(NiNode* pNode, AttachNode* pBone) {
    NODE_TRANSFORM(pNode)->m_kLocalPosition = pBone->GetTranslation();
    NODE_TRANSFORM(pNode)->SetLocalRotation(pBone->GetRotation());
    pBone->m_pNode->AttachChild(pNode, true);
}

void BodyPartManager::RemoveThrownWeapon() {   // 0x00473100
    RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_WEAPON, true, 0);
    if (g_pWorldController->m_pShadowManager && g_pWorldController->m_pShadowManager->m_bUseRealtimeShadows
        && g_pWorldController->GetMobilePlayer() && GetFirstPersonBodyParts() != this) {
        g_pWorldController->m_pShadowManager->UpdateCaster(NODE_TRANSFORM(m_pRootNode)->m_pParent);
    }
}

void BodyPartManager::ShowWeapon(BaseObject* pItem) {   // 0x00473170
    if (!pItem) return;
    int iType = pItem->m_kObjectType.Get();
    if (iType != OBJECT_TYPE_PROBE && iType != OBJECT_TYPE_LOCKPICK && iType != OBJECT_TYPE_WEAPON) return;
    RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_WEAPON, true, 0);
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_WEAPON].m_pItem = pItem;
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_WEAPON].m_pBodyPart = (BodyPart*)pItem;
    NiNode* pNode = ((PhysicalObject*)pItem)->CloneNewModelWithBodyParts(m_pReference);
    if (!pNode) return;
    NODE_PROPERTIES(pNode)->SetName(g_apcBodyPartNames[BODY_PART_WEAPON]);
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_WEAPON].m_pNode = pNode;
    if (IsKindOf(pNode, &NiNode::m_RTTI)) {
        AttachToBone(pNode, &m_akAttachNodes[ATTACH_NODE_WEAPON]);
        // A bow or crossbow stands still at the start of its animation.
        if (pItem->m_kObjectType.Get() == OBJECT_TYPE_WEAPON
            && g_aiWeaponTypeSkills[((Weapon*)pItem)->m_cWeaponType] == SKILL_MARKSMAN && m_pReference) {
            AnimationData* pAnimationData = m_pReference->GetAttachedAnimationData();
            m_fAnimationPhase = pAnimationData->GetActionTiming(
                g_aucWeaponTypeAnimationGroups[((Weapon*)pItem)->m_cWeaponType], 0);
            if (m_fAnimationPhase != 0.0f) SetControllerPhase(pNode, m_fAnimationPhase);
        }
        if (pItem->m_kObjectType.Get() == OBJECT_TYPE_WEAPON && g_pWorldController->GetMobilePlayer() && GetFirstPersonBodyParts() != this) {
            if (g_pWorldController->m_pShadowManager && !g_pWorldController->m_pShadowManager->HideShadowShapes(pNode)) {
                NiPointer<NiAVObject> spShadow = (NiAVObject*)g_pWorldController->m_pShadowManager->GetWeaponShadow(((Weapon*)pItem)->m_cWeaponType);
                if (spShadow) {
                    spShadow = AsAVObject(g_pDataHandler->CloneNode((NiNode*)(NiAVObject*)spShadow));
                    pNode->AttachChild(spShadow, true);
                }
            }
            if (g_pWorldController->m_pShadowManager && g_pWorldController->m_pShadowManager->UsesRealtimeShadows())
                g_pWorldController->m_pShadowManager->UpdateCaster(NODE_TRANSFORM(GetRootNode())->GetParent());
        }
    }
    pNode->UpdateEffects();
    pNode->UpdateProperties();
}

void BodyPartManager::ShowShield(BaseObject* pShield, BodyPart* pBodyPart) {   // 0x00473650
    if (!pShield || pShield->m_kObjectType.Get() != OBJECT_TYPE_ARMOR) return;
    if (!pBodyPart || pBodyPart->m_kObjectType.Get() != OBJECT_TYPE_BODY_PART) return;
    RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_SHIELD, true, 0);
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pItem = pShield;
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pBodyPart = pBodyPart;
    // The table wants an attach node; this gives the side of an arm, which is also the right one.
    NiNode* pNode = pBodyPart->CreateNode(m_pReference, &m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_iSkinned,
                                          g_aiAttachNodeSides[BODY_PART_SHIELD], m_pRootNode);
    if (!pNode) return;
    if (pShield->GetEnchantment()) g_pWorldController->AddEnchantmentGlow(pNode, pShield->GetEnchantment());
    NODE_PROPERTIES(pNode)->SetName(g_apcBodyPartNames[BODY_PART_SHIELD]);
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pNode = pNode;
    if (IsKindOf(pNode, &NiNode::m_RTTI)) {
        AttachToBone(pNode, &m_akAttachNodes[ATTACH_NODE_SHIELD]);
        if (pShield->m_kObjectType.Get() == OBJECT_TYPE_ARMOR && g_pWorldController->GetMobilePlayer() && GetFirstPersonBodyParts() != this) {
            if (g_pWorldController->m_pShadowManager && !g_pWorldController->m_pShadowManager->HideShadowShapes(pNode)) {
                NiPointer<NiAVObject> spShadow = (NiAVObject*)g_pWorldController->m_pShadowManager->GetShieldShadow();
                if (spShadow) {
                    spShadow = AsAVObject(g_pDataHandler->CloneNode((NiNode*)(NiAVObject*)spShadow));
                    pNode->AttachChild(spShadow, true);
                }
            }
            if (g_pWorldController->m_pShadowManager && g_pWorldController->m_pShadowManager->UsesRealtimeShadows())
                g_pWorldController->m_pShadowManager->UpdateCaster(NODE_TRANSFORM(GetRootNode())->GetParent());
        }
    }
    pNode->UpdateEffects();
    pNode->UpdateProperties();
}

void BodyPartManager::SetCarriedLight(BaseObject* pLight) {   // 0x00473930
    if (pLight && pLight->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
        RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_SHIELD, true, 0);
        m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pItem = pLight;
        m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pBodyPart = (BodyPart*)pLight;
    }
}

void BodyPartManager::ShowLight(BaseObject* pLight) {   // 0x00473970
    if (!pLight || pLight->m_kObjectType.Get() != OBJECT_TYPE_LIGHT) return;
    RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_SHIELD, true, 0);
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pItem = pLight;
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pBodyPart = (BodyPart*)pLight;
    NiNode* pNode = ((PhysicalObject*)pLight)->CloneNewModelWithBodyParts(m_pReference);
    if (!pNode) return;
    NODE_PROPERTIES(pNode)->SetName(g_apcBodyPartNames[BODY_PART_SHIELD]);
    m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_pNode = pNode;
    if (!m_aakActiveBodyParts[BODY_LAYER_ARMOR][BODY_PART_SHIELD].m_iSkinned && IsKindOf(pNode, &NiNode::m_RTTI)) {
        // Upright in the hand, and moved to where the model says.
        AttachNode* pBone = &m_akAttachNodes[ATTACH_NODE_SHIELD];
        NODE_TRANSFORM(pNode)->SetLocalPosition(pBone->GetTranslation());
        NiMatrix3 kUpright;
        kUpright.MakeXRotation(NI_HALF_PI);
        NODE_TRANSFORM(pNode)->SetLocalRotation(pBone->GetRotation() * kUpright);
        NiNode* pOffset = AsNode(pNode->GetObjectByName("BoneOffset"));
        if (pOffset) NODE_TRANSFORM(pNode)->SetLocalPosition(NODE_TRANSFORM(pOffset)->m_kLocalPosition);
        pBone->m_pNode->AttachChild(pNode, true);
    }
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    if (pPlayer && GetFirstPersonBodyParts() != this) {
        if (g_pWorldController->m_pShadowManager && !g_pWorldController->m_pShadowManager->HideShadowShapes(pNode)) {
            NiPointer<NiAVObject> spShadow = (NiAVObject*)g_pWorldController->m_pShadowManager->GetLightShadow();
            if (spShadow) {
                spShadow = AsAVObject(g_pDataHandler->CloneNode((NiNode*)(NiAVObject*)spShadow));
                pNode->AttachChild(spShadow, true);
            }
        }
        if (g_pWorldController->m_pShadowManager && g_pWorldController->m_pShadowManager->UsesRealtimeShadows())
            g_pWorldController->m_pShadowManager->UpdateCaster(NODE_TRANSFORM(GetRootNode())->GetParent());
    }
    pNode->UpdateEffects();
    pNode->UpdateProperties();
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

void BodyPartManager::UpdateForReference(Reference* pReference) {   // 0x00473ea0
    int aiShownLayers[BODY_PART_COUNT];
    int i;
    m_pReference = pReference;
    for (i = 0; i < BODY_PART_COUNT; i++) {
        aiShownLayers[i] = BODY_LAYER_BASE;
        if (m_aakActiveBodyParts[BODY_LAYER_CLOTHING][i].m_pBodyPart && m_aakActiveBodyParts[BODY_LAYER_CLOTHING][i].m_pBodyPart != BODY_PART_HIDDEN)
            aiShownLayers[i] = BODY_LAYER_CLOTHING;
        if (m_aakActiveBodyParts[BODY_LAYER_ARMOR][i].m_pBodyPart && m_aakActiveBodyParts[BODY_LAYER_ARMOR][i].m_pBodyPart != BODY_PART_HIDDEN)
            aiShownLayers[i] = BODY_LAYER_ARMOR;
    }
    for (i = 0; i < BODY_PART_COUNT; i++) {
        int iLayer = aiShownLayers[i];
        if (!m_aakActiveBodyParts[iLayer][i].m_pBodyPart || m_aakActiveBodyParts[iLayer][i].m_pBodyPart == BODY_PART_HIDDEN) continue;
        int iNode = g_aiBodyPartAttachNodes[i];
        if (!m_akAttachNodes[iNode].m_pNode) continue;
        int iSide = g_aiAttachNodeSides[iNode];
        NiNode* pNode;
        if (m_aakActiveBodyParts[iLayer][i].m_pBodyPart->m_kObjectType.Get() != OBJECT_TYPE_BODY_PART) {
            pNode = ((PhysicalObject*)m_aakActiveBodyParts[iLayer][i].m_pBodyPart)->CloneNewModelWithBodyParts(m_pReference);
        } else {
            pNode = m_aakActiveBodyParts[iLayer][i].m_pBodyPart->CreateNode(m_pReference, &m_aakActiveBodyParts[iLayer][i].m_iSkinned, iSide, m_pRootNode);
        }
        if (!pNode) continue;
        for (int iOther = 0; iOther < BODY_LAYER_COUNT; iOther++) RemoveActiveBodyPart(iOther, i, false, 0);
        NODE_PROPERTIES(pNode)->SetName(g_apcBodyPartNames[i]);
        BodyPart*& rpBodyPart = m_aakActiveBodyParts[iLayer][i].m_pBodyPart;

        // A skinned part of an NPC is scaled with the skeleton; undo that.
        if (m_aakActiveBodyParts[iLayer][i].m_iSkinned) {
            BaseObject* pBase = pReference->m_pBaseObject;
            if (pBase->m_kObjectType.Get() == OBJECT_TYPE_NPC
                && (!g_pWorldController->GetMobilePlayer() || pReference != g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference)) {
                Race* pRace = pBase->GetRace();
                int iFemale = pBase->IsFemale();
                float fHeight = pRace->GetHeight(iFemale);
                float fWeight = pRace->GetWeightScale(iFemale);
                if (fHeight != 1.0f || fWeight != 1.0f) {
                    NiMatrix3 kScale(g_kDefaultOrientation);
                    NiMatrix3 kRotation(NODE_TRANSFORM(pNode)->GetLocalRotation());
                    float fUndoHeight = 1.0f / fHeight;
                    float fUndoWeight = 1.0f / fWeight;
                    kScale.m_pEntry[0][0] = fUndoWeight;
                    kScale.m_pEntry[1][1] = fUndoWeight;
                    kScale.m_pEntry[2][2] = fUndoHeight;
                    kRotation = kRotation * kScale;
                    NODE_TRANSFORM(pNode)->SetLocalRotation(kRotation);
                }
            }
        }

        if (!m_aakActiveBodyParts[iLayer][i].m_iSkinned && IsKindOf(pNode, &NiNode::m_RTTI)) {
            NODE_TRANSFORM(pNode)->m_kLocalPosition = m_akAttachNodes[iNode].GetTranslation();
            if (rpBodyPart->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
                NiMatrix3 kUpright;
                kUpright.MakeXRotation(NI_HALF_PI);
                NODE_TRANSFORM(pNode)->SetLocalRotation(m_akAttachNodes[iNode].GetRotation() * kUpright);
                NiNode* pOffset = AsNode(pNode->GetObjectByName("BoneOffset"));
                if (pOffset) NODE_TRANSFORM(pNode)->m_kLocalPosition = NODE_TRANSFORM(pOffset)->m_kLocalPosition;
            } else {
                NODE_TRANSFORM(pNode)->SetLocalRotation(m_akAttachNodes[iNode].GetRotation());
            }
            m_akAttachNodes[iNode].m_pNode->AttachChild(pNode, true);

            NiPointer<NiAVObject> spShadow;
            if (i == BODY_PART_SHIELD) {
                if (rpBodyPart->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
                    if (g_pWorldController->m_pShadowManager && !g_pWorldController->m_pShadowManager->HideShadowShapes(pNode))
                        spShadow = (NiAVObject*)g_pWorldController->m_pShadowManager->GetLightShadow();
                } else {
                    if (g_pWorldController->m_pShadowManager && !g_pWorldController->m_pShadowManager->HideShadowShapes(pNode))
                        spShadow = (NiAVObject*)g_pWorldController->m_pShadowManager->GetShieldShadow();
                }
                if (spShadow) {
                    spShadow = AsAVObject(g_pDataHandler->CloneNode((NiNode*)(NiAVObject*)spShadow));
                    pNode->AttachChild(spShadow, true);
                    if (g_pWorldController->m_pShadowManager && g_pWorldController->m_pShadowManager->UsesRealtimeShadows())
                        g_pWorldController->m_pShadowManager->UpdateCaster(NODE_TRANSFORM(GetRootNode())->GetParent());
                }
            }
        }
        if (m_aakActiveBodyParts[iLayer][i].m_pItem && m_aakActiveBodyParts[iLayer][i].m_pItem->GetEnchantment())
            g_pWorldController->AddEnchantmentGlow(pNode, m_aakActiveBodyParts[iLayer][i].m_pItem->GetEnchantment());
        m_aakActiveBodyParts[iLayer][i].m_pNode = pNode;
    }
    m_pReference->GetSceneGraphNode()->UpdateProperties();
    m_pReference->GetSceneGraphNode()->UpdateEffects();
}
