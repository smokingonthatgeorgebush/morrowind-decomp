// ReferenceList's constructor.
#include <game/cell.h>

ReferenceList::ReferenceList(Cell* pCell) {
    m_iCount = 0;
    m_pHead = 0;
    m_pTail = 0;
    m_pCell = 0;
}
