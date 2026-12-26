// The dynamic effects that light a scene node. NiNode.h does not declare the list
// yet. Working names.
#ifndef GAME_NODE_EFFECTS_H
#define GAME_NODE_EFFECTS_H

class NiDynamicEffect;
class NiNode;

struct DynamicEffectLink {
    NiDynamicEffect* m_pEffect;        // +0x00
    DynamicEffectLink* m_pNext;        // +0x04
};
struct NodeEffects {
    void AttachEffect(NiDynamicEffect* pEffect);   // 0x006c91e0
    void DetachEffect(NiDynamicEffect* pEffect);   // 0x006c9220
    void DetachAllEffects();                       // 0x006c92c0

    char m_pad00[0xA8];
    DynamicEffectLink m_kEffects;      // +0xA8
};

void SetNodeEffectColor(NiNode* pNode, const unsigned long* puiColor);   // 0x0047bf50
extern const unsigned long g_uiNoGlow;                                   // 0x007de814: black

static inline DynamicEffectLink* FindEffect(DynamicEffectLink* pLink, NiDynamicEffect* pEffect) {
    for (; pLink; pLink = pLink->m_pNext) {
        if (pLink->m_pEffect == pEffect) return pLink;
    }
    return 0;
}

static inline void ClearGlowColor(NiNode* pNode) {
    unsigned long uiColor = g_uiNoGlow;
    SetNodeEffectColor(pNode, &uiColor);
}

#endif // GAME_NODE_EFFECTS_H
