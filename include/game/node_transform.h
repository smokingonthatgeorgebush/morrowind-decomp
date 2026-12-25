// The transforms and the parent of a scene node (NiAVObject's; NetImmerse's own header
// does not declare it yet).
#ifndef GAME_NODE_TRANSFORM_H
#define GAME_NODE_TRANSFORM_H

#include <game/ni_matrix.h>
#include <ni/NiPoint3.h>

class NiNode;

struct NodeTransform {
    const NiMatrix3& GetLocalRotation() const { return *(const NiMatrix3*)m_pLocalRotation; }
    void SetLocalRotation(const NiMatrix3& kRotation) { ((NiMatrix3*)&m_pLocalRotation)->Assign(kRotation); }

    const NiPoint3& GetLocalPosition() const { return m_kLocalPosition; }
    void SetLocalPosition(const NiPoint3& kPosition) { m_kLocalPosition = kPosition; }
    NiNode* GetParent() const { return m_pParent; }

    char m_pad00[0x18];
    NiNode* m_pParent;            // +0x18
    char m_pad1C[0x2C - 0x1C];
    void* m_pLocalRotation;       // +0x2C: points at the matrix, and is what NiMatrix3::Assign takes
    NiPoint3 m_kLocalPosition;    // +0x30
    float m_fLocalScale;          // +0x3C
    NiMatrix3 m_kWorldRotation;   // +0x40
    NiPoint3 m_kWorldPosition;    // +0x64
};

#define NODE_TRANSFORM(pNode) ((NodeTransform*)(NiNode*)(pNode))

#endif // GAME_NODE_TRANSFORM_H
