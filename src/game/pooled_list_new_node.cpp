// Taking a node from the pool, growing it by a block when empty.
#include <game/pooled_list.h>

void PooledList::NewNode(Node*& pNode) {
    if (!m_pFree) {
        Block* pBlock = new Block(m_uiBlockSize);
        pBlock->m_pNext = m_pBlocks;
        m_pBlocks = pBlock;
        m_pFree = pBlock->m_pNodes;
    }
    pNode = m_pFree;
    m_pFree = m_pFree->m_pNext;
}
