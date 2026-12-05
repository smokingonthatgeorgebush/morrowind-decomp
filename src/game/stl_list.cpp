// TES3's linked list: clearing the nodes.
#include <game/stl_list.h>

void StlList::RemoveAll() {
    while (m_pHead) {
        Node* pNext = m_pHead->m_pNext;
        // The redundant guard reproduces the original's delete null-check.
        if (m_pHead) delete m_pHead;
        m_pHead = pNext;
    }
    m_uiCount = 0;
    m_pHead = 0;
    m_pTail = 0;
}
