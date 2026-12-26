// The children of an NiNode, an NiTArray<NiAVObjectPtr> at +0x90 that
// ni/NiNode.h does not declare yet.
#ifndef GAME_NODE_CHILDREN_H
#define GAME_NODE_CHILDREN_H

#include <ni/NiNode.h>

struct ChildArray {
    unsigned int GetSize() const { return m_uiSize; }
    unsigned int GetCount() const { return m_uiCount; }
    NiPointer<NiAVObject>& GetAt(unsigned int i) const { return m_aspItems[i]; }

    void* m_pVirtualTable;             // +0x00
    NiPointer<NiAVObject>* m_aspItems; // +0x04
    unsigned int m_uiMaxSize;          // +0x08
    unsigned int m_uiSize;             // +0x0C
    unsigned int m_uiCount;            // +0x10: the slots in use
};

struct NodeChildren {
    unsigned int GetSize() const { return m_kChildren.GetSize(); }
    unsigned int GetCount() const { return m_kChildren.GetCount(); }
    // Null past the end, and for a free slot.
    NiAVObject* GetAt(unsigned int i) const {   // 0x0041ca30 (out of line)
        if (m_kChildren.GetSize() <= i) return 0;
        return m_kChildren.GetAt(i);
    }

    char m_pad00[0x90];
    ChildArray m_kChildren;            // +0x90
};

#define NODE_CHILDREN(pNode) ((NodeChildren*)(NiNode*)(pNode))

// The virtual function after NiNode::DetachChild, which leaves a free slot.
struct DetachingNode : public NiNode {
    virtual NiPointer<NiAVObject> DetachChildAt(unsigned int i);   // 0x9C
};

#endif // GAME_NODE_CHILDREN_H
