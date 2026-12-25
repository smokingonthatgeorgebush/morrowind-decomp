// AnimationData: posing the model, the movement in an animation, and the face.
#include <float.h>
#include <game/animation_data.h>
#include <game/debug.h>
#include <game/node_transform.h>
#include <game/util.h>

void AnimationData::PoseLowerBody(unsigned char ucGroup, int iBodyPart, int iStartFlag) {   // 0x00470d40
    if (iBodyPart != ANIM_PART_LOWER_BODY) return;
    switch (g_aiAnimGroupAttackKind[ucGroup]) {
    case ATTACK_KIND_NONE_ONCE:
        switch (iStartFlag) {
        case ANIM_START_AT_ONCE:
            break;
        default:
            return;
        }
        if (m_acCurrentAnimGroup[ANIM_PART_LOWER_BODY] == m_acCurrentAnimGroup[ANIM_PART_UPPER_BODY]) {
            m_afTiming[ANIM_PART_LOWER_BODY] = m_afTiming[ANIM_PART_UPPER_BODY];
        }
        m_pActorNode->Update(m_afTiming[ANIM_PART_LOWER_BODY], true, true);
        break;
    case ATTACK_KIND_NONE:
        if (iStartFlag <= ANIM_START_QUEUED || iStartFlag > ANIM_START_AT_ONCE_LOOP) return;
        if (m_acCurrentAnimGroup[ANIM_PART_LOWER_BODY] == m_acCurrentAnimGroup[ANIM_PART_UPPER_BODY]) {
            m_afTiming[ANIM_PART_LOWER_BODY] = m_afTiming[ANIM_PART_UPPER_BODY];
        }
        m_pActorNode->Update(m_afTiming[ANIM_PART_LOWER_BODY], true, true);
        break;
    case ATTACK_KIND_CREATURE:
    case ATTACK_KIND_PROJECTILE:
    case ATTACK_KIND_SHIELD:
    case ATTACK_KIND_PICK_PROBE:
    case ATTACK_KIND_SPELL:
    case ATTACK_KIND_MELEE:
        if (m_acCurrentAnimGroup[ANIM_PART_LOWER_BODY] == m_acCurrentAnimGroup[ANIM_PART_UPPER_BODY]) {
            m_afTiming[ANIM_PART_LOWER_BODY] = m_afTiming[ANIM_PART_UPPER_BODY];
        }
        m_pActorNode->Update(m_afTiming[ANIM_PART_LOWER_BODY], true, true);
        break;
    }
}

void AnimationData::UpdateMovementDelta(float fTiming, NiPoint3* pPosition, bool bPositionOnly) {   // 0x00470320
    if (!m_spMovementRootNode) return;
    m_pActorNode->UpdateControllers(fTiming);
    if (_isnan(m_kPositionDeltaMovementRoot.x)) ReportWarning("Animation::UpdateDelta #QNAN 1");
    if (!bPositionOnly && !_isnan(NODE_TRANSFORM(m_spMovementRootNode)->m_kLocalPosition.x)) {
        const NiPoint3& kPosition = NODE_TRANSFORM(m_spMovementRootNode)->m_kLocalPosition;
        NiPoint3 kMoved;
        kMoved.x = kPosition.x - pPosition->x;
        kMoved.y = kPosition.y - pPosition->y;
        kMoved.z = kPosition.z - pPosition->z;
        m_kPositionDeltaMovementRoot.x += kMoved.x;
        m_kPositionDeltaMovementRoot.y += kMoved.y;
        m_kPositionDeltaMovementRoot.z += kMoved.z;
    }
    if (_isnan(m_kPositionDeltaMovementRoot.x)) ReportWarning("Animation::UpdateDelta #QNAN 2");
    *pPosition = NODE_TRANSFORM(m_spMovementRootNode)->m_kLocalPosition;
}

// pResults[i] = kRotation * pPoints[i] + kTranslation. Working name.
void TransformPoints(const NiMatrix3& kRotation, const NiPoint3& kTranslation, unsigned int uiCount,
                     const NiPoint3* pPoints, NiPoint3* pResults);   // 0x006e8760

bool AnimationData::GetMovementDelta(NiPoint3* pResult, bool bRotate, bool bFlat) {   // 0x00470400
    if (!m_pActorNode) return false;
    NiPoint3 kTranslation = NiPoint3::ZERO;
    NiPoint3 kDelta;
    kDelta.x = m_kPositionDeltaMovementRoot.x;
    kDelta.y = m_kPositionDeltaMovementRoot.y;
    kDelta.z = m_kPositionDeltaMovementRoot.z;
    NiMatrix3 kRotation(NODE_TRANSFORM(m_pActorNode)->GetLocalRotation());
    if (bFlat) kDelta.z = 0.0f;
    if (bRotate) {
        TransformPoints(kRotation, kTranslation, 1, &kDelta, pResult);
    } else {
        *pResult = kDelta;
    }
    return true;
}

// The original goes backwards from the end of the morph, by as much of its
// start time.
void AnimationData::SetHeadMorphPhase(int iMorph, float fPhase) {   // 0x00470700
    if (!m_pHeadGeometry) return;
    float fClamped = fPhase;
    if (fPhase > 1.0f) {
        fClamped = 1.0f;
    } else if (fPhase < 0.0f) {
        fClamped = 0.0f;
    }
    m_fHeadMorphTiming = m_akHeadMorphs[iMorph].m_fEndTime - m_akHeadMorphs[iMorph].m_fStartTime * fClamped;
    m_pHeadGeometry->Update(m_fHeadMorphTiming, true, true);
}

// Two to five seconds between blinks. A blink waits while the actor talks.
void AnimationData::UpdateHeadMorph() {   // 0x00470780
    if (!m_pHeadGeometry) return;
    if (m_fTimeToNextBlink != 0.0f) {
        m_fTimeToNextBlink -= m_fDeltaTime;
        if (m_fTimeToNextBlink <= 0.0f) {
            if (m_fLipsyncLevel > 0.0f) {
                m_fTimeToNextBlink = 0.1f;
            } else {
                m_fTimeToNextBlink = 0.0f;
                m_fHeadMorphTiming = m_akHeadMorphs[HEAD_MORPH_BLINK].m_fStartTime;
            }
        }
    } else {
        m_fHeadMorphTiming += m_fDeltaTime;
    }
    if (m_fLipsyncLevel > 0.0f) {
        m_fHeadMorphTiming =
            (m_akHeadMorphs[HEAD_MORPH_TALK].m_fEndTime - m_akHeadMorphs[HEAD_MORPH_TALK].m_fStartTime) * m_fLipsyncLevel;
    } else if (m_fTimeToNextBlink == 0.0f) {
        if (m_fHeadMorphTiming < m_akHeadMorphs[HEAD_MORPH_BLINK].m_fStartTime) {
            m_fHeadMorphTiming = m_akHeadMorphs[HEAD_MORPH_BLINK].m_fStartTime;
        } else if (m_fHeadMorphTiming > m_akHeadMorphs[HEAD_MORPH_BLINK].m_fEndTime) {
            m_fTimeToNextBlink = (TES3_Rand(0) % 300) * 0.01f + 2.0f;
            m_fHeadMorphTiming = m_akHeadMorphs[HEAD_MORPH_TALK].m_fStartTime;
        }
    }
    m_pHeadGeometry->Update(m_fHeadMorphTiming, true, true);
}
