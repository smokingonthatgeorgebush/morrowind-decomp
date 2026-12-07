// TES3's linked list: searching, removing and the destructor.
#include <game/iterated_list.h>

namespace {
// A node as the list builds and deletes it: deleting one unlinks it again.
struct ListNode : public IteratedList::Node {
    ~ListNode() {
        if (m_pPrev) m_pPrev->m_pNext = m_pNext;
        else if (m_pNext) m_pNext->m_pPrev = 0;
        if (m_pNext) m_pNext->m_pPrev = m_pPrev;
        else if (m_pPrev) m_pPrev->m_pNext = 0;
    }
};

inline IteratedList::Node* First(IteratedList* pList) {
    pList->m_pCursor = pList->m_pHead;
    return pList->m_pHead;
}

inline IteratedList::Node* Next(IteratedList* pList) {
    if (pList->m_pCursor) pList->m_pCursor = pList->m_pCursor->m_pNext;
    else pList->m_pCursor = pList->m_pHead;
    return pList->m_pCursor;
}

// Searches without moving the cursor.
inline IteratedList::Node* Find(IteratedList* pList, void* pData) {
    IteratedList::Node* pOldCursor = pList->m_pCursor;
    for (IteratedList::Node* p = First(pList); p; p = Next(pList)) {
        if (pData == p->m_pData) {
            pList->m_pCursor = pOldCursor;
            return p;
        }
    }
    pList->m_pCursor = pOldCursor;
    return 0;
}

inline void DeleteNodes(IteratedList* pList) {
    pList->m_pCursor = pList->m_pHead;
    while (pList->m_pCursor) {
        IteratedList::Node* pNext = pList->m_pCursor->m_pNext;
        delete (ListNode*)pList->m_pCursor;
        pList->m_pCursor = pNext;
    }
    pList->m_pHead = 0;
    pList->m_pTail = 0;
    pList->m_uiCount = 0;
}
}

StandaloneNode::StandaloneNode(void* pData) {
    m_pPrev = 0;
    m_pNext = 0;
    m_pData = pData;
}

StandaloneNode::~StandaloneNode() {
    if (m_pPrev) m_pPrev->m_pNext = m_pNext;
    else if (m_pNext) m_pNext->m_pPrev = 0;
    if (m_pNext) m_pNext->m_pPrev = m_pPrev;
    else if (m_pPrev) m_pPrev->m_pNext = 0;
}

IteratedList::~IteratedList() {
    DeleteNodes(this);
}

void IteratedList::Clear() {
    DeleteNodes(this);
}

void IteratedList::AddList(IteratedList* pList) {
    if (pList->m_uiCount) {
        Node* pOldCursor = m_pCursor;
        for (Node* p = First(pList); p; p = Next(pList)) {
            if (!Find(this, p->m_pData)) AddTail(p->m_pData);
        }
        m_pCursor = pOldCursor;
    }
}

void IteratedList::AddUnique(void* pData) {
    if (pData) {
        Node* pOldCursor = m_pCursor;
        if (!Find(this, pData)) AddTail(pData);
        m_pCursor = pOldCursor;
    }
}

void IteratedList::InsertAtPadded(void* pData, unsigned int uiIndex) {
    if (uiIndex < m_uiCount) {
        InsertAt(pData, uiIndex);
    } else {
        while (uiIndex > m_uiCount) AddTail(0);
        AddTail(pData);
    }
}

void IteratedList::RemoveNode(Node* pNode) {
    Node* pOldCursor = m_pCursor;
    if (pNode) {
        Node* pPrev = pNode->m_pPrev;
        Node* pNext = pNode->m_pNext;
        if (pPrev) pPrev->m_pNext = pNext;
        if (pNext) pNext->m_pPrev = pPrev;
        if (m_pCursor == pNode) m_pCursor = pPrev;
        else m_pCursor = pOldCursor;
        if (m_pHead == pNode) m_pHead = pNext;
        if (m_pTail == pNode) m_pTail = pPrev;
        delete (ListNode*)pNode;
        m_uiCount--;
    }
}

IteratedList::Node* IteratedList::FindData(void* pData) {
    return Find(this, pData);
}

bool IteratedList::Contains(void* pData) {
    return Find(this, pData) ? true : false;
}

int IteratedList::IndexOf(void* pData) {
    int iIndex = 0;
    for (Node* p = First(this); p; iIndex++, p = Next(this)) {
        if (pData == p->m_pData) return iIndex;
    }
    return -1;
}

void IteratedList::SwapData(void* pFirst, void* pSecond) {
    Node* pFirstNode = Find(this, pFirst);
    Node* pSecondNode = Find(this, pSecond);
    if (pFirstNode && pSecondNode) {
        void* pData = pFirstNode->m_pData;
        pFirstNode->m_pData = pSecondNode->m_pData;
        pSecondNode->m_pData = pData;
    }
}

void IteratedList::SwapNodes(Node* pFirst, Node* pSecond) {
    void* pData = pFirst->m_pData;
    pFirst->m_pData = pSecond->m_pData;
    pSecond->m_pData = pData;
}
