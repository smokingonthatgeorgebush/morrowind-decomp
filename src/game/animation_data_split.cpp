// AnimationData: sorting a model's keyframes by body part, and finding the
// keyframes of its head.
#include <stdlib.h>
#include <string.h>
#include <game/animation_data.h>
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
extern const char* g_pcHeadBoneName;                                       // 0x007894a0: "Head"

static inline NiKeyframeController* FindController(KeyframeSequence* pSequence, const char* pcBone) {
    for (unsigned int i = 0; i < pSequence->m_kBoneNames.m_uiSize; i++) {
        if (_stricmp(pcBone, pSequence->m_kBoneNames.m_pItems[i]) == 0) return pSequence->m_kControllers.m_pItems[i];
    }
    return 0;
}

// Replaces the one sequence with everything in it by three, unless that was
// done before for another actor, and copies them to the layer.
//
// NOT MATCHING YET (0x0046bb50): 509 of 509 bytes, 3 different: the original
// has base and index the other way around in the three reads of a bone's name
// ([ecx+edx] for [edx+ecx]). Tried: local pointers, helpers, other index types
// and pointer arithmetic.
bool AnimationData::SplitSequence(KeyframeSequence** apSequences, int iLayer) {
    bool bSplit = true;
    if (!apSequences[1] && apSequences[0]) {
        KeyframeSequence* pWhole = apSequences[0];
        int iPartsWithBones = 0;
        for (int iPart = 0; iPart < ANIM_PART_COUNT; iPart++) {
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

struct TextKey {
    float m_fTime;
    char* m_pcText;
};

// NiTextKeyExtraData.
struct TextKeyData {
    virtual ~TextKeyData();
    virtual const NiRTTI* GetRTTI() const;

    char m_pad04[0x14 - 4];
    unsigned int m_uiKeyCount;                     // +0x14
    TextKey* m_pKeys;                              // +0x18
};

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

// The geometry is the first below the head bone of the model; the text keys are
// on pHead. Without times for both morphs the head does not move.
//
// NOT MATCHING YET (0x004704b0): 477 bytes against 489. In the search of the
// head bone's children the original keeps the address of their count in EBP and
// the bone on the stack; ours reads both through the bone. Tried: references
// to the count and to the array, getters and local pointers.
void AnimationData::SetHeadNode(NiNode* pHead) {
    m_pHeadGeometry = 0;
    if (!pHead || !m_pActorNode) return;
    NiNode* pHeadBone = (NiNode*)m_pActorNode->GetObjectByName(g_pcHeadBoneName);
    if (!pHeadBone) return;
    NiNode* pHeadNode = (NiNode*)(IsNode(pHead) ? pHead : 0);
    if (!pHeadNode) return;
    TextKeyData* pData = ((ExtraDataObject*)pHeadNode)->GetFirstExtraData();
    if (!pData || !IsKindOf(pData, &NiTextKeyExtraData::m_RTTI)) return;

    for (unsigned int i = 0; i < ChildrenOf(pHeadBone)->GetSize(); i++) {
        NiAVObject* pChild = ChildrenOf(pHeadBone)->GetAt(i);
        if (pChild && IsKindOf(pChild, &NiGeometry::m_RTTI)) {
            m_pHeadGeometry = pChild;
            break;
        }
    }
    if (!m_pHeadGeometry) return;

    TextKeyData* pTextKeys = IsKindOf(pData, &NiTextKeyExtraData::m_RTTI) ? pData : 0;
    unsigned int uiKeyCount = pTextKeys->m_uiKeyCount;
    TextKey* pKeys = pTextKeys->m_pKeys;
    for (int iMorph = 0; iMorph < 2; iMorph++) {
        for (int iEnd = 0; iEnd < 2; iEnd++) {
            for (unsigned int i = 0; i < uiKeyCount; i++) {
                if (strstr(pKeys[i].m_pcText, g_aapcHeadMorphKeys[iMorph][iEnd])) {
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
