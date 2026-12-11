// Taking either end off the pooled list.
#include <game/pooled_list.h>

void* PooledList::RemoveHead() {
    Node* pHead = m_pHead;
    m_pHead = pHead->m_pNext;
    if (m_pHead) m_pHead->m_pPrev = 0;
    else m_pTail = 0;
    return FreeNode(pHead);
}

void* PooledList::RemoveTail() {
    Node* pTail = m_pTail;
    m_pTail = pTail->m_pPrev;
    if (m_pTail) m_pTail->m_pNext = 0;
    else m_pHead = 0;
    return FreeNode(pTail);
}
