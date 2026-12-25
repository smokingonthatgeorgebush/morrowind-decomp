// The children of an NiNode, an NiTArray at +0x90 that ni/NiNode.h does not
// declare yet.
#ifndef GAME_NODE_CHILDREN_H
#define GAME_NODE_CHILDREN_H

#include <ni/NiAVObject.h>

struct NodeChildren {
    unsigned int GetSize() const { return m_uiSize; }
    // Null past the end, and for a free slot.
    NiAVObject* GetAt(unsigned int i) { return m_uiSize <= i ? 0 : m_apChildren[i]; }

    char m_pad00[0x94];
    NiAVObject** m_apChildren;         // +0x94
    unsigned int m_uiMaxSize;          // +0x98
    unsigned int m_uiSize;             // +0x9C
};

#endif // GAME_NODE_CHILDREN_H
