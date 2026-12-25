// TES3::BodyPart: construction, loading and saving, and the model an actor shows
// for a body part. CreateNode has to follow the others: what VC6 compiled before
// changes how it lays out the loop and the endings. An alphabetical include order
// does too.
#include <windows.h>
#include <game/tes3_file.h>
#include <stdio.h>
#include <string.h>
#include <game/body_part.h>
#include <game/body_part_manager.h>
#include <game/util.h>
#include <game/debug.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <ni/NiNode.h>
#include <game/body_part_nodes.h>
#include <game/data_handler.h>
#include <game/empty_node.h>
#include <game/node_cast.h>
#include <game/node_properties.h>
#include <game/node_queries.h>
#include <game/node_skin.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>
#include <ni/NiClasses.h>

BodyPart::BodyPart() {
    m_pcFileName = 0;
    m_pcRaceName = 0;
    TES3_SetStringSlot(&m_pcFileName, 0);
    TES3_SetStringSlot(&m_pcRaceName, 0);
    memset(&m_cPart, 0, 4);   // part, vampiric, flags, part type
    m_spMirroredNode = 0;
    m_kObjectType.m_iType = OBJECT_TYPE_BODY_PART;
}

// BYDT is the part, vampire flag, flags and part type.
bool BodyPart::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->WriteChunkData('MANF', GetRaceID(), lstrlenA(GetRaceID()) + 1);
    pFile->WriteChunkData('TDYB', &m_cPart, 4);
    pFile->EndRecord();
    return true;
}

void BodyPart::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'YDOB') {
        TES3_SetStringSlot(&m_pcRaceName, pFrom->GetRaceID());
        SetModelPath(pFrom->GetModelPath());
        *(int*)&m_cPart = *(int*)&((BodyPart*)pFrom)->m_cPart;
    }
}

// An older, longer BYDT keeps each field in its own dword.
bool BodyPart::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'YDOB') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    char acBuffer[32];
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(acBuffer, 32);
            PhysicalObject::SetID(acBuffer);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'LDOM':
            pFile->ReadChunkData(acBuffer, 32);
            SetModelPath(acBuffer);
            break;
        case 'TDYB':
            switch (pFile->m_kCurrentChunkHeader.m_uiSize) {
            default:
                ReportWarning("Unrecognized OBJ_BODY data struct in file '%s'!\r\n", pFile->m_szFileName);
                break;
            case 16: {
                int aiData[4];
                pFile->ReadChunkData(aiData, 16);
                m_cPart = aiData[0];
                m_bVampiric = *(bool*)&aiData[1];
                m_ucFlags = aiData[2];
                m_cPartType = aiData[3];
                break;
            }
            case 4:
                pFile->ReadChunkData(&m_cPart, 4);
                break;
            }
            // Any other value counts as set.
            if (*(signed char*)&m_bVampiric >= 2) *(signed char*)&m_bVampiric = 1;
            break;
        case 'MANF':
            pFile->ReadChunkData(acBuffer, 32);
            TES3_SetStringSlot(&m_pcRaceName, acBuffer);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

// The left side shows a mirrored copy, which stays unless the model is skinned.
void BodyPart::ReleaseNode(Reference* pReference, int iSide, int iSkinned) {   // 0x004a1d80
    if (iSide != BODY_SIDE_NONE && iSide != BODY_SIDE_RIGHT && !iSkinned) return;
    BaseObject::ReleaseClone((int)pReference);
    if (m_spMirroredNode) {
        NiNode* pParent = NODE_TRANSFORM(m_spMirroredNode)->m_pParent;
        if (pParent) pParent->DetachChild(m_spMirroredNode);
        m_spMirroredNode = 0;
    }
}

struct NamedObject {
    const char* GetName();   // 0x006ea1b0
};

// The model as seen in a mirror, for the left side of the body. Working name.
class MirroredNode : public EmptyNode {
public:
    MirroredNode(NiNode* pModel);      // 0x00476010
};

struct DynamicEffectLink {
    void* m_pEffect;                   // +0x00
    DynamicEffectLink* m_pNext;        // +0x04
};
struct NodeEffects {
    char m_pad00[0xA8];
    DynamicEffectLink m_kEffects;      // +0xA8
};
void SetNodeEffectColor(NiNode* pNode, const unsigned long* puiColor);   // 0x0047bf50
extern const unsigned long g_uiNoGlow;                                   // 0x007de814: black
extern const char* const g_apcBodyPartShapeNames[];                      // 0x0079267c: "Head", "Hair", ...

static inline NiNode* CastToNode(NiNode* pObject) {
    return pObject ? (((KindOfObject*)pObject)->IsKindOf(&NiNode::m_RTTI) ? pObject : 0) : 0;
}

static inline bool ReplaceBone(SkinInstance* pSkin, NiNode* pRoot, unsigned int uiBone, const char* pcName) {
    NiAVObject* pBone = pRoot->GetObjectByName(pcName);
    if (!pBone) {
        ReportWarning("NiBone \"%s\" not found!\r\n", pcName);
        return false;
    }
    pSkin->m_apBones[uiBone] = pBone;
    return true;
}

static inline DynamicEffectLink* FindEffect(DynamicEffectLink* pLink, void* pEffect) {
    for (; pLink; pLink = pLink->m_pNext) {
        if (pLink->m_pEffect == pEffect) return pLink;
    }
    return 0;
}

static inline void ClearGlowColor(NiNode* pNode) {
    unsigned long uiColor = g_uiNoGlow;
    SetNodeEffectColor(pNode, &uiColor);
}

// The model to hang on an attach node: a clone of the record's model, or of its
// mirror image for the left side. A skinned model is taken apart instead: its
// shapes move below a new node beside the skeleton and use the skeleton's bones.
NiNode* BodyPart::CreateNode(Reference* pReference, int* piSkinned, int iSide, NiNode* pSkeleton) {   // 0x004a1760
    NiNode* pNode = 0;
    NiPointer<NiNode> spOld;
    char* pcName = g_kThreadSafeStringBuffer.Get();
    char* pcNumber = g_kThreadSafeStringBuffer.GetSecondary();
    if (!m_spSceneNode) pNode = BaseObject::CloneModelForReference(pReference, 0);
    if (!m_spSceneNode) return 0;
    *piSkinned = HasSkinnedGeometry(CastToNode(m_spSceneNode));
    if ((*piSkinned || iSide != BODY_SIDE_LEFT) && !pNode) pNode = BaseObject::CloneModelForReference(pReference, 0);

    if (*piSkinned && pSkeleton) {
        // Its shapes go below a new node next to the skeleton, and use the
        // bones of the skeleton.
        int iShape = -1;
        bool bMissingBone = false;
        bool bFound = false;
        bool bOldSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        pSkeleton->Update(0.0f, false, true);
        NiNode* pRoot = (NiNode*)pNode->GetObjectByName(((NamedObject*)pSkeleton)->GetName());
        if (!pRoot) return pNode;
        NODE_TRANSFORM(pRoot)->m_kLocalPosition = NODE_TRANSFORM(pSkeleton)->m_kWorldPosition;
        NODE_TRANSFORM(pRoot)->SetLocalRotation(NODE_TRANSFORM(pSkeleton)->m_kWorldRotation);
        pRoot->Update(0.0f, false, true);
        NiNode* pParts = new EmptyNode;
        NiPointer<NiNode> spParts = pParts;
        NODE_TRANSFORM(pParts)->m_kLocalPosition = NiPoint3::ZERO;
        NODE_TRANSFORM(pParts)->SetLocalRotation(g_kIdentityMatrix);
        if (IsKindOf(pSkeleton, &NiNode::m_RTTI)) NODE_TRANSFORM(pSkeleton)->GetParent()->AttachChild(pParts, true);

        // "Tri Left Hand", then "Tri Left Hand 0", "Tri Left Hand 1", ...
        for (;;) {
            switch (iSide) {
            case BODY_SIDE_NONE:
                sprintf(pcName, "Tri %s", g_apcBodyPartShapeNames[m_cPart]);
                break;
            case BODY_SIDE_RIGHT:
                sprintf(pcName, "Tri Right %s", g_apcBodyPartShapeNames[m_cPart]);
                break;
            case BODY_SIDE_LEFT:
                sprintf(pcName, "Tri Left %s", g_apcBodyPartShapeNames[m_cPart]);
                break;
            }
            if (iShape != -1) {
                sprintf(pcNumber, " %d", iShape);
                strcat(pcName, pcNumber);
            }
            NiAVObject* pShape = FindShape(pRoot, pcName);
            if (!pShape) {
                if (iShape != -1) break;
            } else if (IsKindOf(pShape, &NiGeometry::m_RTTI)) {
                SkinInstance* pSkin = ((SkinnedShape*)pShape)->GetSkin();
                bFound = true;
                if (pSkin) {
                    SkinData* pSkinData = pSkin->GetSkinData();
                    unsigned int uiBones = pSkinData->GetBoneCount();
                    NiAVObject** apBones = pSkin->GetBones();
                    for (unsigned int i = 0; i < uiBones; i++) {
                        strcpy(pcName, ((NamedObject*)apBones[i])->GetName());
                        if (!ReplaceBone(pSkin, pSkeleton, i, pcName)) bMissingBone = true;
                    }
                    pSkin->SetRootParent(pParts);
                    pParts->AttachChild(pShape, true);
                    pShape->UpdateWorldVertices();
                    pShape->UpdateWorldNormals();
                }
            }
            iShape++;
        }
        if (!bFound) ReportWarning("Not able to find %s part in %s.\r\n", g_apcBodyPartShapeNames[m_cPart], PhysicalObject::GetObjectID());
        g_bSuppressWarningDialog = false;
        if (bMissingBone) {
            ReportWarning("NiBone problem with %s for \"%s\".\r\nView warnings.txt for bone problems.\r\n",
                          g_apcBodyPartShapeNames[m_cPart], PhysicalObject::GetObjectID());
        }
        g_bSuppressWarningDialog = bOldSuppress;
        if (pNode) {
            // Nothing else refers to what is left of the clone.
            spOld = pNode;
            if (NODE_TRANSFORM(pNode)->GetParent()) NODE_TRANSFORM(pNode)->GetParent()->DetachChild(pNode);
            spOld = 0;
        }
        pNode = pParts;
    } else if (iSide == BODY_SIDE_LEFT) {
        if (!m_spMirroredNode && m_spSceneNode) {
            m_spMirroredNode = new MirroredNode(m_spSceneNode);
            sprintf(pcName, "COPY %s", PhysicalObject::GetObjectID());
            NODE_PROPERTIES(m_spMirroredNode)->SetName(pcName);
            NiNode* pMirrored = m_spMirroredNode;
            if (pMirrored) {
                if (FindEffect(&((NodeEffects*)pMirrored)->m_kEffects, g_pWorldController->m_pKeptLight)) ClearGlowColor(pMirrored);
                g_pWorldController->RemoveEffectTexture(pMirrored);
            }
        }
        if (m_spMirroredNode) {
            spOld = pNode;
            spOld = 0;
            pNode = (NiNode*)g_pDataHandler->CloneNode(m_spMirroredNode);
            sprintf(pcName, "CLONE %s", PhysicalObject::GetObjectID());
            NODE_PROPERTIES(pNode)->SetName(pcName);
        }
    }
    if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
    return pNode;
}
