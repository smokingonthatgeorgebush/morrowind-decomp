// TES3's linked list: inserting, moving and removing single nodes.
#include <game/stl_list.h>

inline void StlList::Unlink(Node* pNode) {
    if (pNode == m_pHead) m_pHead = m_pHead->m_pNext;
    if (pNode == m_pTail) m_pTail = m_pTail->m_pPrev;
    if (pNode->m_pPrev) pNode->m_pPrev->m_pNext = pNode->m_pNext;
    if (pNode->m_pNext) pNode->m_pNext->m_pPrev = pNode->m_pPrev;
    m_uiCount--;
}

inline void StlList::LinkAfter(Node* pNode, Node* pAfter) {
    pNode->m_pPrev = pAfter;
    if (pAfter) {
        pNode->m_pNext = pAfter->m_pNext;
        pAfter->m_pNext = pNode;
    } else {
        pNode->m_pNext = 0;
    }
    if (!pNode->m_pNext) m_pTail = pNode;
    if (!pNode->m_pPrev) m_pHead = pNode;
    m_uiCount++;
}

StlList::Node::Node() {
    m_pPrev = 0;
    m_pNext = 0;
    m_pData = 0;
}

StlList::Node* StlList::InsertAfter(Node* pAfter, void* pData) {
    Node* pNode = new Node;
    pNode->m_pPrev = pAfter;
    if (pAfter) {
        pNode->m_pNext = pAfter->m_pNext;
        pAfter->m_pNext = pNode;
    } else {
        pNode->m_pNext = m_pHead;
        if (m_pHead) m_pHead->m_pPrev = pNode;
    }
    if (!pNode->m_pNext) m_pTail = pNode;
    if (!pNode->m_pPrev) m_pHead = pNode;
    pNode->m_pData = pData;
    m_uiCount++;
    return pNode;
}

void StlList::MoveAfter(Node* pNode, Node* pAfter) {
    if (pNode) Unlink(pNode);
    LinkAfter(pNode, pAfter);
}

void StlList::MoveBefore(Node* pNode, Node* pBefore) {
    if (pNode) Unlink(pNode);
    if (!pBefore) {
        pNode->m_pNext = 0;
        pNode->m_pPrev = m_pTail;
        if (m_pTail) m_pTail->m_pNext = pNode;
        m_pTail = pNode;
        if (!pNode->m_pPrev) m_pHead = pNode;
    } else if (!pBefore->m_pPrev) {
        pNode->m_pPrev = 0;
        pNode->m_pNext = m_pHead;
        if (m_pHead) m_pHead->m_pPrev = pNode;
        m_pHead = pNode;
        if (!pNode->m_pNext) m_pTail = pNode;
    } else {
        LinkAfter(pNode, pBefore->m_pPrev);
    }
}

void StlList::Remove(Node* pNode) {
    if (pNode) {
        Unlink(pNode);
        delete pNode;
    }
}

void StlList::AddNodeTail(Node* pNode) {
    LinkAfter(pNode, m_pTail);
}

StlList::Node* StlList::FindNode(void* pData) {
    for (Node* pNode = m_pHead; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_pData == pData) return pNode;
    }
    return 0;
}
