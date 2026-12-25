// The parts of an actor's model that are not drawn.
#include <string.h>
#include <game/audio_controller.h>
#include <game/body_part_manager.h>
#include <game/body_part_nodes.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_skin.h>
#include <game/node_transform.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>
#include <ni/NiClasses.h>

// NiObjectNET's name.
struct NamedObject {
    const char* GetName();   // 0x006ea1b0
};

extern const char* g_apcBoundingBoxNames[];   // 0x00789498: ends with an empty name

NiAVObject* FindShadowShape(NiAVObject* pObject) {   // 0x004724f0
    if (pObject && ((KindOfObject*)pObject)->IsKindOf(&NiGeometry::m_RTTI)) {
        if (((SceneObjectFlags*)pObject)->IsShadow()) return pObject;
    } else if (pObject && ((KindOfObject*)pObject)->IsKindOf(&NiNode::m_RTTI)) {
        NodeChildren* pChildren = (NodeChildren*)pObject;
        int i = pChildren->GetSize();
        while (i--) {
            NiAVObject* pShape = FindShadowShape(pChildren->GetAt(i));
            if (pShape) return pShape;
        }
    }
    return 0;
}

// Only a model nothing refers to yet can have bounding box nodes.
void DetachBoundingBox(NiNode* pNode, bool bAllShapes) {   // 0x00472b70
    if (!pNode->m_uiRefCount) {
        for (int i = 0; *g_apcBoundingBoxNames[i]; i++) {
            NiAVObject* pBox;
            while ((pBox = pNode->GetObjectByName(g_apcBoundingBoxNames[i])) != 0) NODE_TRANSFORM(pBox)->m_pParent->DetachChild(pBox);
        }
    }
    DetachHelperShapes(pNode, bAllShapes);
}

void DetachHelperShapes(NiNode* pNode, bool bAllShapes) {   // 0x00472c00
    NodeChildren* pChildren = (NodeChildren*)pNode;
    unsigned int uiCount = pChildren->GetSize();
    for (unsigned int i = 0; i < uiCount; i++) {
        NiAVObject* pChild = pChildren->GetAt(i);
        if (!pChild) continue;
        if (IsKindOf(pChild, &NiGeometry::m_RTTI)) {
            const char* pcName = ((NamedObject*)pChild)->GetName();
            if (((SceneObjectFlags*)pChild)->IsShadow()) {
                pChild->SetAppCulled(true);
            } else if (pcName) {
                if (!_strnicmp("Tri Shadow", pcName, 10)) {
                    pChild->SetAppCulled(true);
                    ((SceneObjectFlags*)pChild)->m_usFlags |= SCENE_OBJECT_SHADOW;
                } else if (!((bAllShapes && !_stricmp(pcName, "Tri Bounding Box"))
                             || (!bAllShapes && _strnicmp(pcName, "Tri Bip", 7)))) {
                    pNode->DetachChild(pChild);
                    continue;
                }
            }
        }
        if (IsKindOf(pChild, &NiNode::m_RTTI)) DetachHelperShapes((NiNode*)pChild, bAllShapes);
    }
}

// Makes a skin use the bone with that name of another skeleton.
static inline bool ReplaceBone(SkinInstance* pSkin, NiNode* pRoot, unsigned int uiBone, const char* pcName) {
    NiAVObject* pBone = pRoot->GetObjectByName(pcName);
    if (!pBone) {
        ReportWarning("NiBone \"%s\" not found!\r\n", pcName);
        return false;
    }
    pSkin->m_apBones[uiBone] = pBone;
    return true;
}

BodyPartManager::BodyPartManager(NiNode* pModel, Reference* pReference) {   // 0x00472580
    // A model without a shape for its shadow gets the one of its race's skeleton.
    if (!FindShadowShape(pModel) && g_pWorldController->GetMobilePlayer()) {
        Reference* pFirstPerson = g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference;
        if (pReference != pFirstPerson) {
            NiAVObject* pShape = 0;
            if (pReference->m_pBaseObject->GetRace() && pReference->m_pBaseObject->GetRace()->GetBeast())
                pShape = g_pDataHandler->m_pNonDynamicData->GetBaseBeastSkeleton(0);
            if (!pShape) {
                int iFemale = pReference->m_pBaseObject->IsFemale();
                if (iFemale == 1) pShape = g_pDataHandler->m_pNonDynamicData->GetBaseSkeleton(iFemale, 0);
                if (!pShape) pShape = g_pDataHandler->m_pNonDynamicData->GetBaseSkeleton(0, 0);
            }
            pShape = FindShadowShape(pShape);
            if (pShape) pShape = g_pDataHandler->CloneNode((NiNode*)pShape);
            if (pShape) {
                NiNode* pRoot = (NiNode*)pModel->GetObjectByName("Bip01");
                if (IsKindOf(pShape, &NiGeometry::m_RTTI)) {
                    SkinInstance* pSkin = ((SkinnedShape*)pShape)->m_pSkin;
                    if (pSkin) {
                        SkinData* pSkinData = pSkin->m_pSkinData;
                        unsigned int uiBones = pSkinData->m_uiBones;
                        NiAVObject** apBones = pSkin->m_apBones;
                        bool bMissing = false;
                        bool bOldSuppress = g_bSuppressWarningDialog;
                        char* pcName = g_kThreadSafeStringBuffer.Get();
                        g_bSuppressWarningDialog = true;
                        for (unsigned int i = 0; i < uiBones; i++) {
                            strcpy(pcName, ((NamedObject*)apBones[i])->GetName());
                            if (!ReplaceBone(pSkin, pRoot, i, pcName)) bMissing = true;
                        }
                        pSkin->m_pRootParent = pRoot;
                        pRoot->AttachChild(pShape, true);
                        pShape->UpdateWorldVertices();
                        pShape->UpdateWorldNormals();
                        g_bSuppressWarningDialog = false;
                        if (bMissing) ReportWarning("NiBone problem with NPC shadows for \"%s\".\r\n", pReference->m_pBaseObject->GetObjectID());
                        g_bSuppressWarningDialog = bOldSuppress;
                    }
                }
            }
        }
    }

    memset(this, 0, sizeof(BodyPartManager));
    m_pRootNode = (NiNode*)pModel->GetObjectByName("Bip01");
    DetachBoundingBox(pModel, true);
    NiMatrix3 kMirror;
    kMirror.MakeXRotation(NI_PI);
    for (int i = 0; i < ATTACH_NODE_COUNT; i++) {
        NiPointer<NiAVObject> spNode = pModel->GetObjectByName(g_apcAttachNodeNames[i]);
        if (spNode) {
            if (i != ATTACH_NODE_WEAPON && i != ATTACH_NODE_SHIELD) {
                // The node only marks a place on the bone above it.
                m_akAttachNodes[i].SetNode(NODE_TRANSFORM((NiAVObject*)spNode)->GetParent());
                if (!m_akAttachNodes[i].GetNode()) {
                    ReportWarning("Parent bone for \"%s\" not found.\r\n", g_apcAttachNodeNames[i]);
                } else {
                    m_akAttachNodes[i].MarkFound();
                    m_akAttachNodes[i].SetTranslation(NODE_TRANSFORM((NiAVObject*)spNode)->GetLocalPosition());
                    if (g_aiAttachNodeSides[i] == BODY_SIDE_LEFT) {
                        m_akAttachNodes[i].SetRotation(NODE_TRANSFORM((NiAVObject*)spNode)->GetLocalRotation() * kMirror);
                    } else {
                        m_akAttachNodes[i].SetRotation(NODE_TRANSFORM((NiAVObject*)spNode)->GetLocalRotation());
                    }
                    m_akAttachNodes[i].GetNode()->DetachChild(spNode);
                    spNode = 0;
                }
            } else if (IsKindOf((NiAVObject*)spNode, &NiNode::m_RTTI)) {
                m_akAttachNodes[i].MarkFound();
                m_akAttachNodes[i].SetNode((NiNode*)(NiAVObject*)spNode);
                m_akAttachNodes[i].SetTranslation(NiPoint3::ZERO);
                m_akAttachNodes[i].SetRotation(g_kIdentityMatrix);
            }
        }
    }
}
