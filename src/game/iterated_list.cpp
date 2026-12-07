// TES3's linked list: the constructors and the cursor-based traversal.
#include <game/iterated_list.h>

namespace {
// A node as the list builds it.
struct ListNode : public IteratedList::Node {
    ListNode(void* pData) {
        m_pPrev = 0;
        m_pNext = 0;
        m_pData = pData;
    }
};

inline IteratedList::Node* GetFirstInline(IteratedList* pList) {
    pList->m_pCursor = pList->m_pHead;
    return pList->m_pHead;
}

inline IteratedList::Node* GetNextInline(IteratedList* pList) {
    if (pList->m_pCursor) pList->m_pCursor = pList->m_pCursor->m_pNext;
    else pList->m_pCursor = pList->m_pHead;
    return pList->m_pCursor;
}

// Searches without moving the cursor.
inline IteratedList::Node* Find(IteratedList* pList, void* pData) {
    IteratedList::Node* pOldCursor = pList->m_pCursor;
    for (IteratedList::Node* p = GetFirstInline(pList); p; p = GetNextInline(pList)) {
        if (pData == p->m_pData) {
            pList->m_pCursor = pOldCursor;
            return p;
        }
    }
    pList->m_pCursor = pOldCursor;
    return 0;
}

inline void LinkTail(IteratedList* pList, IteratedList::Node* pNode) {
    if (pList->m_pHead) {
        IteratedList::Node* pTail = pList->m_pTail;
        pList->m_pTail = pNode;
        pTail->m_pNext = pNode;
        pNode->m_pPrev = pTail;
        pNode->m_pNext = 0;
    } else {
        pList->m_pHead = pNode;
        pList->m_pTail = pNode;
        pNode->m_pPrev = 0;
        pNode->m_pNext = 0;
    }
}
}

IteratedList::IteratedList() {
    m_pCursor = 0;
    m_uiCount = 0;
    m_pHead = 0;
    m_pTail = 0;
}

// NOT MATCHING YET (0x0047e360): 79 vs 81 bytes; the original keeps a
// second zero register for the new node's previous pointer.
void IteratedList::AddTail(void* pData) {
    LinkTail(this, new ListNode(pData));
    m_uiCount++;
}

void IteratedList::RemoveData(void* pData) {
    Node* pNode = Find(this, pData);
    if (pData) RemoveNode(pNode);
}

void IteratedList::RemoveAll() {
    if (m_uiCount) {
        Node* p;
        while ((p = GetFirstInline(this)) != 0) RemoveNode(p);
    }
}

IteratedList::Node* IteratedList::GetNext() {
    return GetNextInline(this);
}

IteratedList::Node* IteratedList::GetAt(unsigned int uiIndex) {
    if (uiIndex < m_uiCount && m_uiCount) {
        m_pCursor = m_pHead;
        while (uiIndex--) m_pCursor = m_pCursor->m_pNext;
        return m_pCursor;
    }
    return 0;
}
