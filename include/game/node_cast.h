// NetImmerse's run-time type test, as the game inlines it. Working names.
#ifndef GAME_NODE_CAST_H
#define GAME_NODE_CAST_H

#include <ni/NiNode.h>

// What an NiRTTI holds (its own header does not declare it).
struct NodeCastRtti {
    const char* m_pcName;        // +0x00
    const NiRTTI* m_pBase;       // +0x04
};

// Whether an object is of a class or one derived from it (NiObject::IsKindOf).
template <class T> static inline bool IsKindOf(const T* pObject, const NiRTTI* pKind) {
    for (const NiRTTI* pRTTI = pObject->GetRTTI(); pRTTI; pRTTI = ((const NodeCastRtti*)pRTTI)->m_pBase) {
        if (pRTTI == pKind) return true;
    }
    return false;
}

// NiObject::IsKindOf as the game calls it where it is not inlined.
struct KindOfObject {
    bool IsKindOf(const NiRTTI* pKind) const;   // 0x004113d0
};

static inline bool IsNode(NiAVObject* pObject) {
    for (const NiRTTI* pRTTI = pObject->GetRTTI(); pRTTI; pRTTI = ((const NodeCastRtti*)pRTTI)->m_pBase) {
        if (pRTTI == &NiNode::m_RTTI) return true;
    }
    return false;
}

static inline NiNode* AsNode(NiAVObject* pObject) {
    if (pObject) return (NiNode*)(IsNode(pObject) ? pObject : 0);
    return 0;
}

#endif // GAME_NODE_CAST_H
