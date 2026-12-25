// The local transform of a node in the sky (NiAVObject's; NetImmerse's own
// header does not declare it yet).
#ifndef GAME_SKY_NODE_H
#define GAME_SKY_NODE_H

#include <game/ni_matrix.h>
#include <ni/NiPoint3.h>

struct SkyNodeTransform {
    void SetLocalRotation(const NiMatrix3& kRotation) { ((NiMatrix3*)&m_pLocalRotation)->Assign(kRotation); }

    char m_pad00[0x2C];
    void* m_pLocalRotation;       // +0x2C: only NiMatrix3::Assign uses it here
    NiPoint3 m_kLocalPosition;    // +0x30
};

#define SKY_NODE(pNode) ((SkyNodeTransform*)(NiNode*)(pNode))

#endif // GAME_SKY_NODE_H
