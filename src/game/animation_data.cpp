// TES3::AnimationData: an actor's animation state.
#include <float.h>
#include <string.h>
#include <game/animation_data.h>
#include <game/keyframe_sequence.h>

// No animation group is playing on any layer.
AnimationData::AnimationData() {
    memset(this, 0, sizeof(*this));
    memset(m_aiCurrentAnimGroupLayer, 0xFF, sizeof(m_aiCurrentAnimGroupLayer));
    memset(m_acAnimGroupLayers, 0xFF, sizeof(m_acAnimGroupLayers));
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
    if (m_acAnimGroupLayers[ucGroup] == -1) return false;
    return true;
}

bool AnimationData::SetActorNode(KeyframeDefinition* pKeyframes, NiNode* pActorNode, bool bByPart, int iLayer) {   // 0x0046b950
    if (pActorNode && !m_apKeyframeLayers[iLayer][ANIM_PART_LOWER_BODY]) {
        m_pActorNode = pActorNode;
        m_pSpine1Node = (NiNode*)m_pActorNode->GetObjectByName("Bip01 Spine1");
        m_pSpine2Node = (NiNode*)m_pActorNode->GetObjectByName("Bip01 Spine2");
        m_pHeadNode = (NiNode*)m_pActorNode->GetObjectByName("Bip01 Head");
        m_pKeyframeManager = new KeyframeManager(m_pActorNode);
        SetLayerKeyframes(pKeyframes, iLayer, bByPart);
        return true;
    }
    return false;
}
