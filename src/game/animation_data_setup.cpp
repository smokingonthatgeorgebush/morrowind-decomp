// AnimationData: the keyframes and groups of a model, and letting go of them.
#include <stdlib.h>
#include <string.h>
#include <game/animation_data.h>
#include <game/debug.h>
#include <game/keyframe_sequence.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <ni/NiClasses.h>

extern const char* g_pcAnimGroupListName;                  // 0x007c952c

// Cast a scene object to this (NiObjectNET::RemoveController).
struct ManagedObject {
    void RemoveController(KeyframeManager* pManager);      // 0x006ea450
};

AnimationData::~AnimationData() {   // 0x0046b830
    for (int iGroup = 0; iGroup < ANIM_GROUP_COUNT; iGroup++) {
        if (m_appAnimGroupSoundGens[iGroup]) delete[] m_appAnimGroupSoundGens[iGroup];
    }
    if (m_pKeyframeManager) {
        m_pKeyframeManager->DeactivateAll();
        m_pKeyframeManager->RemoveAllSequences();
        NiAVObject* pTarget = m_pKeyframeManager->m_pTarget;
        if (pTarget && IsNode(pTarget)) ((ManagedObject*)pTarget)->RemoveController(m_pKeyframeManager);
    }
    for (int iLayer = 0; iLayer < ANIM_LAYER_COUNT; iLayer++) {
        for (int iPart = 0; iPart < ANIM_PART_COUNT; iPart++) delete m_apKeyframeLayers[iLayer][iPart];
    }
    m_spMovementRootNode = 0;
}

bool AnimationData::SetLayerKeyframes(KeyframeDefinition* pKeyframes, int iLayer, bool bByPart) {   // 0x0046ba30
    if (!m_pActorNode || !pKeyframes || m_apKeyframeLayers[iLayer][ANIM_PART_LOWER_BODY]) return false;
    if (bByPart && m_pActorNode->GetObjectByName("Bip01")) {
        MakeInPlace(pKeyframes->m_apSequences[0]);
        if (SplitSequence(pKeyframes->m_apSequences, iLayer)) {
            m_pKeyframeManager->AddSequence(m_apKeyframeLayers[iLayer][ANIM_PART_LOWER_BODY]);
            m_pKeyframeManager->AddSequence(m_apKeyframeLayers[iLayer][ANIM_PART_UPPER_BODY]);
            m_pKeyframeManager->AddSequence(m_apKeyframeLayers[iLayer][ANIM_PART_LEFT_ARM]);
        } else {
            ReportWarning("%s animation keyframes do not belong to anim groups!\r\n", pKeyframes->m_pcName);
        }
        return true;
    }
    MakeInPlace(pKeyframes->m_apSequences[0]);
    KeyframeSequence* pWhole = pKeyframes->m_apSequences[0];
    m_apKeyframeLayers[iLayer][ANIM_PART_LOWER_BODY] = CopySequence(pWhole, 1);
    m_pKeyframeManager->AddSequence(m_apKeyframeLayers[iLayer][ANIM_PART_LOWER_BODY]);
    return true;
}

// The first group a model gets (Idle) is also the next one to play.
void AnimationData::MergeAnimGroups(AnimationGroup* pGroup, int iLayer) {   // 0x004708d0
    for (; pGroup; pGroup = pGroup->m_pNextGroup) {
        unsigned char ucGroup = pGroup->m_ucGroup;
        if ((unsigned char)m_acCurrentAnimGroup[ANIM_PART_LOWER_BODY] == ANIM_GROUP_NO_GROUP &&
            ucGroup == ANIM_GROUP_IDLE && m_ucNextAnimGroup == ANIM_GROUP_NO_GROUP) {
            m_ucNextAnimGroup = ANIM_GROUP_IDLE;
        }
        pGroup->CalculateTimes();
        m_apAnimationGroups[ucGroup] = pGroup;
        m_acAnimGroupLayers[ucGroup] = iLayer;
        CalculateRootTravelDistance(ucGroup);

        if (m_appAnimGroupSoundGens[ucGroup]) delete[] m_appAnimGroupSoundGens[ucGroup];
        m_appAnimGroupSoundGens[ucGroup] = 0;
        m_aucAnimGroupSoundGenCounts[ucGroup] = pGroup->GetSoundGenCount();
        if (m_aucAnimGroupSoundGenCounts[ucGroup]) {
            g_pcAnimGroupListName = "animation Sound";
            m_appAnimGroupSoundGens[ucGroup] = new AnimationGroup::SoundGenKey*[m_aucAnimGroupSoundGenCounts[ucGroup]];
            for (int i = 0; i < m_aucAnimGroupSoundGenCounts[ucGroup]; i++) {
                m_appAnimGroupSoundGens[ucGroup][i] = pGroup->GetSoundGenKey(i);
            }
            for (int iFirst = 0; iFirst < m_aucAnimGroupSoundGenCounts[ucGroup] - 1; iFirst++) {
                for (int iSecond = iFirst + 1; iSecond < m_aucAnimGroupSoundGenCounts[ucGroup]; iSecond++) {
                    if (m_appAnimGroupSoundGens[ucGroup][iSecond]->m_iFrame <
                        m_appAnimGroupSoundGens[ucGroup][iFirst]->m_iFrame) {
                        AnimationGroup::SoundGenKey* pKey = m_appAnimGroupSoundGens[ucGroup][iFirst];
                        m_appAnimGroupSoundGens[ucGroup][iFirst] = m_appAnimGroupSoundGens[ucGroup][iSecond];
                        m_appAnimGroupSoundGens[ucGroup][iSecond] = pKey;
                    }
                }
            }
        }
    }
}
