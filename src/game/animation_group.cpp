// TES3::AnimationGroup: the times of its actions and sounds.
#include <float.h>
#include <game/anim_group.h>
#include <game/animation_group.h>
#include <game/debug.h>

// Frames in the text keys are fifteenths of a second.
#define SECONDS_PER_FRAME (1.0f / 15.0f)

static inline AnimationGroup::SoundGenKey* GetKey(AnimationGroup* pGroup, unsigned int uiKey) {
    return uiKey < pGroup->m_uiSoundGenCount ? &pGroup->m_pSoundGenKeys[uiKey] : 0;
}

void AnimationGroup::CalculateTimes() {   // 0x00492b70
    if (m_pfActionTimes) return;
    if (m_uiActionCount) {
        m_pfActionTimes = new float[m_uiActionCount];
    } else {
        m_pfActionTimes = 0;
    }
    for (unsigned int i = 0; i < m_uiActionCount; i++) {
        m_pfActionTimes[i] = m_piActionFrames[i] * SECONDS_PER_FRAME;
        if (_isnan(m_pfActionTimes[i])) {
            ReportWarning("#QNAN time calced for frame %i of %i in anim %s.", i, m_uiActionCount,
                          g_apcAnimationGroupNames[m_ucGroup]);
        }
    }
    if (m_pSoundGenKeys) {
        for (unsigned int uiKey = 0; uiKey < m_uiSoundGenCount; uiKey++) {
            GetKey(this, uiKey)->m_fTime = GetKey(this, uiKey)->m_iFrame * SECONDS_PER_FRAME;
        }
    }
}

float AnimationGroup::GetActionTime(int iAction) {   // 0x00492ce0
    if (iAction < 0) {
        ReportWarning("Invalid anim group action (action %d too small) in %s (%d).", iAction,
                      g_apcAnimationGroupNames[m_ucGroup], m_ucGroup);
        return 0.0f;
    }
    if ((unsigned int)iAction >= m_uiActionCount) {
        ReportWarning("Invalid anim group action (action %d too big %d max) in %s (%d).", iAction, m_uiActionCount,
                      g_apcAnimationGroupNames[m_ucGroup], m_ucGroup);
        return 0.0f;
    }
    if (_isnan(m_pfActionTimes[iAction])) {
        ReportWarning("Time %d in group %d is QNAN", iAction, m_ucGroup);
        return 0.0f;
    }
    return m_pfActionTimes[iAction];
}
