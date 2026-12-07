// TES3's own doubly linked list (MWSE: se::StlList): a count and the end
// nodes, each node holding its data first. One non-template set of
// functions serves every element type, so the data is a void* here.
#ifndef GAME_STL_LIST_H
#define GAME_STL_LIST_H

#include <mw/common.h>

class StlList {
public:
    struct Node {
        void* m_pData;     // +0x00
        Node* m_pPrev;     // +0x04
        Node* m_pNext;     // +0x08
    };

    StlList();                        // 0x004d3fb0 (folded)
    ~StlList() { RemoveAll(); }       // does not free the data

    // The linker folded both with identical one-line getters:
    // 0x004f1ab0 is also ReferenceList::GetHead.
    unsigned int GetCount();          // 0x004ee8b0 (folded)
    Node* GetHead();                  // 0x004f1ab0
    Node* GetNextNode(Node* pNode);   // 0x004d4270
    void AddTail(void* pData);        // 0x004d3fc0
    void RemoveAll();                 // 0x004d4230: deletes nodes, not data

    unsigned int m_uiCount;   // +0x00
    Node* m_pHead;            // +0x04
    Node* m_pTail;            // +0x08
};
MW_ASSERT_OFFSET(StlList, m_pHead, 0x04);
MW_ASSERT_SIZE(StlList, 0x0C);

#endif // GAME_STL_LIST_H
