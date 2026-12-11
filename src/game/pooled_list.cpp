// A list with its own node pool.
#include <game/pooled_list.h>

void PooledList::FreeBlocks() {
    Block* p = m_pBlocks;
    while (p) {
        Block* pBlock = p;
        p = p->m_pNext;
        delete pBlock;
    }
    m_iCount = 0;
    m_pHead = 0;
    m_pTail = 0;
    m_pFree = 0;
    m_pBlocks = 0;
}
