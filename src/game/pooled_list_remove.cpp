// Taking nodes out of the pooled list.
#include <game/pooled_list.h>

void* PooledList::Remove(Node*& pNode) {
    if (pNode == m_pHead) {
        pNode = pNode->m_pNext;
        Node* pHead = m_pHead;
        m_pHead = pHead->m_pNext;
        if (m_pHead) m_pHead->m_pPrev = 0;
        else m_pTail = 0;
        return FreeNode(pHead);
    }
    if (pNode == m_pTail) {
        pNode = 0;
        Node* pTail = m_pTail;
        m_pTail = pTail->m_pPrev;
        if (m_pTail) m_pTail->m_pNext = 0;
        else m_pHead = 0;
        return FreeNode(pTail);
    }
    Node* p = pNode;
    Node* pNext = p->m_pNext;
    Node* pPrev = p->m_pPrev;
    pNode = pNext;
    if (pPrev) pPrev->m_pNext = pNext;
    if (pNext) pNext->m_pPrev = pPrev;
    return FreeNode(p);
}
