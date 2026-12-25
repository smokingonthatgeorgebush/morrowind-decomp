// The local transform of a scene node (NiAVObject's; NetImmerse's own header
// does not declare it yet).
#ifndef GAME_NODE_TRANSFORM_H
#define GAME_NODE_TRANSFORM_H

#include <game/ni_matrix.h>
#include <ni/NiPoint3.h>

struct NodeTransform {
    const NiMatrix3& GetLocalRotation() const { return *(const NiMatrix3*)m_pLocalRotation; }
    void SetLocalRotation(const NiMatrix3& kRotation) { ((NiMatrix3*)&m_pLocalRotation)->Assign(kRotation); }

    char m_pad00[0x2C];
    void* m_pLocalRotation;       // +0x2C: points at the matrix, and is what NiMatrix3::Assign takes
    NiPoint3 m_kLocalPosition;    // +0x30
    float m_fLocalScale;          // +0x3C
    char m_pad40[0x64 - 0x40];
    NiPoint3 m_kWorldPosition;    // +0x64
};

#define NODE_TRANSFORM(pNode) ((NodeTransform*)(NiNode*)(pNode))

#endif // GAME_NODE_TRANSFORM_H
