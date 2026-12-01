// NiCollisionGroup: a set of colliders tested against each other. Its fields
// are not declared yet.
#ifndef NI_COLLISION_GROUP_H
#define NI_COLLISION_GROUP_H

class NiAVObject;
class NiNode;

// The scene graph root an object collides as (MWSE findRootCollisionNode).
NiNode* FindRootCollisionNode(NiAVObject* pObject);   // 0x006a3080

class NiCollisionGroup {
public:
    void AddCollider(NiAVObject* pCollider, int iUnknown1, int iUnknown2);   // 0x006fd440
    void RemoveCollider(NiAVObject* pCollider);                              // 0x006fd5a0
    void FUN_006fd610(NiAVObject* pObject);   // removes an entry of the second array
    void RemoveAll();                                                        // 0x006fd680
    bool ContainsCollider(NiAVObject* pCollider);                            // 0x006fd800
};

#endif // NI_COLLISION_GROUP_H
