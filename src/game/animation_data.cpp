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
