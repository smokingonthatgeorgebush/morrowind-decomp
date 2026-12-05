// TES3's linked list: the constructors and the cursor-based traversal.
#include <game/iterated_list.h>

namespace {
inline IteratedList::Node* GetFirstInline(IteratedList* pList) {
    pList->m_pCursor = pList->m_pHead;
    return pList->m_pHead;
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
    Node* pNode = new Node;
    if (pNode) {
        pNode->m_pPrev = 0;
        pNode->m_pNext = 0;
        pNode->m_pData = pData;
    }
    if (m_pHead) {
        Node* pTail = m_pTail;
        m_pTail = pNode;
        pTail->m_pNext = pNode;
        pNode->m_pPrev = pTail;
        pNode->m_pNext = 0;
    } else {
        m_pHead = pNode;
        m_pTail = pNode;
        pNode->m_pPrev = 0;
        pNode->m_pNext = 0;
    }
    m_uiCount++;
}

// NOT MATCHING YET (0x0047e6a0): the whole search matches except the
// found/not-found cursor restore layout.
void IteratedList::RemoveData(void* pData) {
    Node* pOldCursor = m_pCursor;
    Node* p = GetFirst();
    while (p) {
        if (pData == p->m_pData) break;
        p = GetNext();
    }
    m_pCursor = pOldCursor;
    if (pData) RemoveNode(p);
}

void IteratedList::RemoveAll() {
    if (m_uiCount) {
        Node* p;
        while ((p = GetFirstInline(this)) != 0) RemoveNode(p);
    }
}

IteratedList::Node* IteratedList::GetNext() {
    if (m_pCursor) m_pCursor = m_pCursor->m_pNext;
    else m_pCursor = m_pHead;
    return m_pCursor;
}

// NOT MATCHING YET (0x0047e740): 42 vs 52 bytes; the original's index
// loop keeps a decremented copy of the index in eax.
IteratedList::Node* IteratedList::GetAt(unsigned int uiIndex) {
    if (uiIndex >= m_uiCount) return 0;
    m_pCursor = m_pHead;
    for (unsigned int i = 0; i < uiIndex; i++) m_pCursor = m_pCursor->m_pNext;
    return m_pCursor;
}
