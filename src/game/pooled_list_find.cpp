// Searching the pooled list.
#include <game/pooled_list.h>

static inline void* GetNextData(PooledList::Node*& p) {
    if (!p) return 0;
    void* pData = p->m_pData;
    p = p->m_pNext;
    return pData;
}

PooledList::Node* PooledList::Find(void* pData, Node* pStart) {
    if (!pStart) pStart = m_pHead;
    while (pStart) {
        Node* pNode = pStart;
        if (pData == GetNextData(pStart)) return pNode;
    }
    return 0;
}
