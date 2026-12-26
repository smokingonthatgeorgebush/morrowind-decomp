// NonDynamicData: the cell that a moved reference belongs to.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/reference.h>

// Null for a reference that has not moved to another cell.
Cell* NonDynamicData::FindCellOfMovedReference(Reference* pReference) {   // 0x004c8af0
    if (pReference && pReference->GetMovedReference()) {
        for (StlList::Node* pNode = m_pCells->GetHead(); pNode; pNode = m_pCells->GetNextNode(pNode)) {
            Cell* pCell = (Cell*)pNode->m_pData;
            if (pCell->FindMovedReference(pReference)) return pCell;
        }
    }
    return 0;
}
