// TES3's linked list (MWSE: NI::IteratedList). One non-template set of
// functions serves every element type, so a node's data is a void* here.
#ifndef GAME_ITERATED_LIST_H
#define GAME_ITERATED_LIST_H

#include <mw/common.h>

class IteratedList {
public:
    struct Node {
        Node* m_pPrev;   // +0x00
        Node* m_pNext;   // +0x04
        void* m_pData;   // +0x08
        void* GetData() { return m_pData; }   // 0x004396a0 out of line
    };
    unsigned int GetCount() { return m_uiCount; }   // 0x0050fba0 out of line

    IteratedList();                               // 0x0047e1e0
    virtual ~IteratedList();                      // 0x0047e280
    void AddTail(void* pData);                    // 0x0047e360
    // Working names for those below.
    void AddUnique(void* pData);                  // 0x0047e460: skips null
    // Pads with null entries up to the index.
    void InsertAtPadded(void* pData, unsigned int uiIndex);   // 0x0047e5d0
    bool Contains(void* pData);                   // 0x0047e7d0
    int IndexOf(void* pData);                     // 0x0047e820: moves the cursor
    void SwapData(void* pFirst, void* pSecond);   // 0x0047e860
    void InsertAt(void* pData, int iIndex);       // 0x0047e4d0
    void RemoveNode(Node* pNode);                 // 0x0047e610
    void RemoveData(void* pData);                 // 0x0047e6a0
    void SwapNodes(Node* pFirst, Node* pSecond);  // 0x0047e8f0: working name
    void RemoveAll();                             // 0x0047e6f0
    void Clear();                                 // 0x0047e2f0: working name
    void AddList(IteratedList* pList);            // 0x0047e3c0: working name
    Node* GetFirst();                             // 0x0047e710: also resets the cursor
    Node* GetNext();                              // 0x0047e720: advances the cursor
    Node* GetEnd() { return 0; }                  // 0x00408b30 out of line
    Node* FindData(void* pData);                  // 0x0047e780
    Node* GetAt(unsigned int uiIndex);            // 0x0047e740: moves the cursor there

    unsigned int m_uiCount;   // +0x04
    Node* m_pHead;            // +0x08
    Node* m_pTail;            // +0x0C
    Node* m_pCursor;          // +0x10
};
MW_ASSERT_OFFSET(IteratedList, m_uiCount, 0x04);
MW_ASSERT_OFFSET(IteratedList, m_pCursor, 0x10);
MW_ASSERT_SIZE(IteratedList, 0x14);

// A node on its own, not in any list. Working name.
struct StandaloneNode : public IteratedList::Node {
    StandaloneNode(void* pData);                  // 0x0047e180
    ~StandaloneNode();                            // 0x0047e1a0: unlinks itself
};

#endif // GAME_ITERATED_LIST_H
