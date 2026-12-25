// NiDynamicEffect::AttachAffectedNode, on a light (ni/NiDynamicEffect.h does
// not declare it yet).
#ifndef GAME_AFFECTED_LIGHT_H
#define GAME_AFFECTED_LIGHT_H

class NiNode;

class AffectedLight {
public:
    void AttachAffectedNode(NiNode* pNode);         // 0x006f3790
};

#endif // GAME_AFFECTED_LIGHT_H
