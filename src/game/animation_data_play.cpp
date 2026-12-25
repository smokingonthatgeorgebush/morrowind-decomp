// AnimationData: starting animation groups.
#include <game/animation_data.h>
#include <game/debug.h>
#include <game/keyframe_sequence.h>

// Cast a scene object to this (NiObjectNET::GetName).
struct NamedObject {
    const char* GetName();                         // 0x006ea1b0
};

float AnimationData::GetActionTiming(unsigned char ucGroup, int iAction) {   // 0x00470a70
    if (ucGroup >= ANIM_GROUP_COUNT) {
        ReportWarning("Invalid anim group in '%s' (index %d too big).", ((NamedObject*)m_pActorNode)->GetName(), ucGroup);
        return 0.0f;
    }
    AnimationGroup* pGroup = m_apAnimationGroups[ucGroup];
    if (!pGroup) {
        ReportWarning("No pointer in '%s' for this anim group %s (%d).", ((NamedObject*)m_pActorNode)->GetName(),
                      g_apcAnimationGroupNames[ucGroup], ucGroup);
        return 0.0f;
    }
    return pGroup->GetActionTime(iAction);
}

// A looping group that is playing already is not started again before the end
// of its loop. The steps an attack can be started at depend on its kind.
void AnimationData::PlayAnimationGroupForIndex(unsigned char ucGroup, int iBodyPart, int iStartFlag, int iLoopCount) {   // 0x00470ae0
    if (ucGroup == ANIM_GROUP_NO_GROUP || m_acAnimGroupLayers[ucGroup] == -1) return;
    switch (g_aiAnimGroupAttackKind[ucGroup]) {
    case ATTACK_KIND_NONE_ONCE:
        switch (iStartFlag) {
        case ANIM_START_QUEUED:
            m_ucNextAnimGroup = ucGroup;
            m_iNextLoopCounts = -1;
            return;
        case ANIM_START_AT_ONCE:
            m_ucNextAnimGroup = ANIM_GROUP_NO_GROUP;
            m_acCurrentAnimGroup[iBodyPart] = ucGroup;
            m_aiLoopCounts[iBodyPart] = -1;
            StartCurrentGroup(iBodyPart, 0);
            PoseLowerBody(ucGroup, iBodyPart, ANIM_START_AT_ONCE);
            return;
        }
        break;
    case ATTACK_KIND_NONE:
        if ((unsigned char)m_acCurrentAnimGroup[iBodyPart] == ucGroup &&
            GetActionTiming(m_acCurrentAnimGroup[iBodyPart], ANIM_ACTION_LOOP_STOP) >= m_afTiming[iBodyPart]) {
            m_ucNextAnimGroup = ANIM_GROUP_NO_GROUP;
            return;
        }
        switch (iStartFlag) {
        case ANIM_START_QUEUED:
            m_ucNextAnimGroup = ucGroup;
            m_iNextLoopCounts = iLoopCount;
            return;
        case ANIM_START_AT_ONCE:
            m_ucNextAnimGroup = ANIM_GROUP_NO_GROUP;
            m_acCurrentAnimGroup[iBodyPart] = ucGroup;
            m_aiLoopCounts[iBodyPart] = iLoopCount;
            StartCurrentGroup(iBodyPart, 0);
            PoseLowerBody(ucGroup, iBodyPart, ANIM_START_AT_ONCE);
            return;
        case ANIM_START_AT_ONCE_LOOP:
            m_ucNextAnimGroup = ANIM_GROUP_NO_GROUP;
            m_acCurrentAnimGroup[iBodyPart] = ucGroup;
            m_aiLoopCounts[iBodyPart] = iLoopCount;
            StartCurrentGroup(iBodyPart, 2);
            PoseLowerBody(ucGroup, iBodyPart, ANIM_START_AT_ONCE_LOOP);
            return;
        }
        break;
    case ATTACK_KIND_CREATURE:
    case ATTACK_KIND_PROJECTILE:
    case ATTACK_KIND_SHIELD:
        m_acCurrentAnimGroup[iBodyPart] = ucGroup;
        StartCurrentGroup(iBodyPart, iStartFlag);
        PoseLowerBody(ucGroup, iBodyPart, iStartFlag);
        break;
    case ATTACK_KIND_PICK_PROBE:
        if (iStartFlag == 1 || (iStartFlag > 2 && iStartFlag <= 4)) {
            m_acCurrentAnimGroup[iBodyPart] = ucGroup;
            StartCurrentGroup(iBodyPart, iStartFlag);
            PoseLowerBody(ucGroup, iBodyPart, iStartFlag);
        }
        break;
    case ATTACK_KIND_SPELL:
        switch (iStartFlag) {
        case 3:
        case 4:
        case 9:
        case 10:
        case 11:
            m_acCurrentAnimGroup[iBodyPart] = ucGroup;
            StartCurrentGroup(iBodyPart, iStartFlag);
            PoseLowerBody(ucGroup, iBodyPart, iStartFlag);
        }
        break;
    case ATTACK_KIND_MELEE:
        if (iStartFlag >= 3 && iStartFlag <= 7) {
            m_acCurrentAnimGroup[iBodyPart] = ucGroup;
            StartCurrentGroup(iBodyPart, iStartFlag);
            PoseLowerBody(ucGroup, iBodyPart, iStartFlag);
        }
        break;
    }
}

void AnimationData::StartGroupAt(unsigned char ucGroup, int iAction, float fTiming, int iBodyPart) {   // 0x00471a40
    m_acCurrentAnimGroup[iBodyPart] = ucGroup;
    if (iAction == -1) {
        int iLayer;
        if (ucGroup == ANIM_GROUP_NO_GROUP) {
            iLayer = m_acAnimGroupLayers[ANIM_GROUP_IDLE];
        } else {
            iLayer = m_acAnimGroupLayers[ucGroup];
        }
        if (iLayer != m_aiCurrentAnimGroupLayer[iBodyPart]) {
            if (m_aiCurrentAnimGroupLayer[iBodyPart] != -1 &&
                m_apKeyframeLayers[m_aiCurrentAnimGroupLayer[iBodyPart]][iBodyPart]) {
                m_pKeyframeManager->DeactivateSequence(
                    m_apKeyframeLayers[m_aiCurrentAnimGroupLayer[iBodyPart]][iBodyPart]);
            }
            if (m_apKeyframeLayers[iLayer][iBodyPart]) {
                m_pKeyframeManager->ActivateSequence(m_apKeyframeLayers[iLayer][iBodyPart]);
            }
            m_aiCurrentAnimGroupLayer[iBodyPart] = iLayer;
        }
    } else if (m_acAnimGroupLayers[ucGroup] != -1) {
        StartCurrentGroup(iBodyPart, 3);
        m_aiCurrentActionIndices[iBodyPart] = iAction;
    }
    m_afTiming[iBodyPart] = fTiming;
}
