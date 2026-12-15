// TES3::AnimationData: an actor's animation state.
#include <float.h>
#include <string.h>
#include <game/animation_data.h>

// No animation group is playing on any layer.
AnimationData::AnimationData() {
    memset(this, 0, sizeof(*this));
    memset(m_aiCurrentAnimGroupLayer, 0xFF, sizeof(m_aiCurrentAnimGroupLayer));
    memset(m_aucAnimGroupLayerIndices, 0xFF, sizeof(m_aucAnimGroupLayerIndices));
    memset(m_acCurrentAnimGroup, 0xFF, sizeof(m_acCurrentAnimGroup));
    memset(m_aiLoopCounts, 0xFF, sizeof(m_aiLoopCounts));
    m_fMovementSpeed = 1.0f;
    m_fWeaponSpeed = 1.0f;
    m_ucNextAnimGroup = 0xFF;
    m_iNextLoopCounts = -1;
    m_fLipsyncLevel = -1.0f;
    m_fHeadLookClosestDistance = FLT_MAX;
}

// -1 is kept; anything else is clamped to 0..1.
void AnimationData::SetLipsyncLevel(float fLevel) {
    m_fLipsyncLevel = fLevel;
    if (fLevel != -1.0f) {
        if (fLevel > 1.0f) m_fLipsyncLevel = 1.0f;
        else if (fLevel < 0.0f) m_fLipsyncLevel = 0.0f;
    }
}

bool AnimationData::HasAnimGroupLayer(unsigned char ucGroup) {
    if (m_aucAnimGroupLayerIndices[ucGroup] == 0xFF) return false;
    return true;
}
