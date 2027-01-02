// AnimationData: sorting a model's keyframes by body part, and finding the
// keyframes of its head.
#include <stdlib.h>
#include <string.h>
#include <game/animation_data.h>
#include <game/body_part_manager.h>
#include <game/keyframe_sequence.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <ni/NiClasses.h>

// The bones of each body part, up to an empty name.
extern const char** g_aapcPartBones[ANIM_PART_COUNT];                      // 0x00788b20
// "Special Anim Lower" and so on.
extern const char* g_aapcSequenceNames[ANIM_LAYER_COUNT][ANIM_PART_COUNT]; // 0x007889cc
// The text keys around each HEAD_MORPH_*: "Talk: Start", "Talk: Stop" and so on.
extern const char** g_aapcHeadMorphKeys[2];                                // 0x00788b3c

static inline NiKeyframeController* FindController(KeyframeSequence* pSequence, const char* pcBone) {
    for (unsigned int i = 0; i < pSequence->m_kBoneNames.m_uiSize; i++) {
        if (_stricmp(pcBone, pSequence->m_kBoneNames.m_pItems[i]) == 0) return pSequence->m_kControllers.m_pItems[i];
    }
    return 0;
}

// Replaces the one sequence with everything in it by three, unless that was
// done before for another actor, and copies them to the layer.
bool AnimationData::SplitSequence(KeyframeSequence** apSequences, int iLayer) {   // 0x0046bb50
    bool bSplit = true;
    if (!apSequences[1] && apSequences[0]) {
        KeyframeSequence* pWhole = apSequences[0];
        int iPartsWithBones = 0;
        // The count first: it decides the operand order of the bone name reads below.
        for (int iPart = 0; ANIM_PART_COUNT > iPart; iPart++) {
            KeyframeSequence* pPart = new KeyframeSequence(g_aapcSequenceNames[iLayer][iPart], 1, 1);
            apSequences[iPart] = pPart;
            for (int iBone = 0; strlen(g_aapcPartBones[iPart][iBone]); iBone++) {
                NiKeyframeController* pController = FindController(pWhole, g_aapcPartBones[iPart][iBone]);
                if (pController) pPart->AddController(g_aapcPartBones[iPart][iBone], pController);
            }
            if (pPart->m_kBoneNames.m_uiSize) iPartsWithBones++;
        }
        delete pWhole;
        if (iPartsWithBones != ANIM_PART_COUNT) {
            for (int iPart = 0; iPart < ANIM_PART_COUNT; iPart++) {
                delete apSequences[iPart];
                apSequences[iPart] = 0;
            }
            bSplit = false;
        }
    }
    for (int i = 0; i < ANIM_PART_COUNT; i++) {
        if (apSequences[i]) {
            m_apKeyframeLayers[iLayer][i] = CopySequence(apSequences[i], 1);
        } else {
            m_apKeyframeLayers[iLayer][i] = 0;
        }
    }
    return bSplit;
}

// Cast a node to this for its first extra data.
struct ExtraDataObject {
    TextKeyData* GetFirstExtraData();              // 0x004eee40 (folded)
};

static inline NodeChildren* ChildrenOf(NiNode* pNode) {
    return (NodeChildren*)pNode;
}

static inline void SetTime(float& fTime, float fValue) {
    fTime = fValue;
}

static inline const char* GetText(const NiTextKey& k) { return k.m_pcText; }

static __forceinline bool IsGeometry(NiAVObject* pChild) {
    for (const NiRTTI* pType = pChild->GetRTTI(); pType; pType = ((const NodeCastRtti*)pType)->m_pBase) {
        if (pType == &NiGeometry::m_RTTI) return true;
    }
    return false;
}

// The geometry is the first below the head bone of the model; the text keys are
// on pHead. Without times for both morphs the head does not move.
void AnimationData::SetHeadNode(NiNode* pHead) {   // 0x004704b0
    m_pHeadGeometry = 0;
    if (!pHead || !m_pActorNode) return;
    NiAVObject* pObject = m_pActorNode->GetObjectByName(g_apcAttachNodeNames[BODY_PART_HEAD]);
    if (!pObject) return;
    NiNode* pBone = (NiNode*)pObject;
    NiNode* pHeadNode = (NiNode*)(IsNode(pHead) ? pHead : 0);
    if (!pHeadNode) return;
    TextKeyData* pData = ((ExtraDataObject*)pHeadNode)->GetFirstExtraData();
    if (!pData || !IsKindOf(pData, &NiTextKeyExtraData::m_RTTI)) return;

    // Reusing pObject lets VC6 keep the address of the child count in EBP.
    for (unsigned int i = 0; i < ChildrenOf(pBone)->GetSize(); i++) {
        pObject = ChildrenOf(pBone)->GetAt(i);
        if (pObject && IsGeometry(pObject)) {
            m_pHeadGeometry = pObject;
            break;
        }
    }
    if (!m_pHeadGeometry) return;

    TextKeyData* pTextKeys = IsKindOf(pData, &NiTextKeyExtraData::m_RTTI) ? pData : 0;
    unsigned int uiKeyCount = pTextKeys->m_uiKeyCount;
    NiTextKey* pKeys = pTextKeys->m_pKeys;
    for (int iMorph = 0; iMorph < 2; iMorph++) {
        for (int iEnd = 0; iEnd < 2; iEnd++) {
            for (unsigned int i = 0; i < uiKeyCount; i++) {
                if (strstr(GetText(pKeys[i]), g_aapcHeadMorphKeys[iMorph][iEnd])) {
                    SetTime((&m_akHeadMorphs[iMorph].m_fStartTime)[iEnd], pKeys[i].m_fTime);
                }
            }
        }
    }
    if (m_akHeadMorphs[HEAD_MORPH_TALK].m_fStartTime == m_akHeadMorphs[HEAD_MORPH_TALK].m_fEndTime &&
        m_akHeadMorphs[HEAD_MORPH_BLINK].m_fStartTime == m_akHeadMorphs[HEAD_MORPH_BLINK].m_fEndTime) {
        m_pHeadGeometry = 0;
    }
}
