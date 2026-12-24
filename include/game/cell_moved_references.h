// Cell's moved-reference functions as inlines. The original has them inlined in
// the loaders; cell.cpp holds the members themselves.
#ifndef GAME_CELL_MOVED_REFERENCES_H
#define GAME_CELL_MOVED_REFERENCES_H

#include <game/cell.h>
#include <game/iterated_list.h>

// Cell::FindMovedReference (0x004dc440).
static inline CellMovedReference* FindMovedReferenceInline(Cell* pCell, Reference* pReference) {
    if (pCell->m_pMovedReferences) {
        for (IteratedList::Node* pNode = pCell->m_pMovedReferences->GetFirst(); pNode; pNode = pCell->m_pMovedReferences->GetNext()) {
            CellMovedReference* pMoved = (CellMovedReference*)pNode->m_pData;
            if (pMoved && pMoved->m_pReference == pReference) return pMoved;
        }
    }
    return 0;
}

// The same by the reference's source ID.
static inline CellMovedReference* FindMovedReferenceBySourceIDInline(Cell* pCell, unsigned int uiSourceID) {
    if (pCell->m_pMovedReferences) {
        for (IteratedList::Node* pNode = pCell->m_pMovedReferences->GetFirst(); pNode; pNode = pCell->m_pMovedReferences->GetNext()) {
            CellMovedReference* pMoved = (CellMovedReference*)pNode->m_pData;
            if (pMoved && pMoved->m_uiSourceID == uiSourceID) return pMoved;
        }
    }
    return 0;
}

// Cell::RemoveMovedReference (0x004dc550); the last one takes the list with it.
static inline void RemoveMovedReferenceInline(Cell* pCell, CellMovedReference* pMoved) {
    pCell->m_pMovedReferences->RemoveData(pMoved);
    if (!pCell->m_pMovedReferences->m_uiCount) {
        delete pCell->m_pMovedReferences;
        pCell->m_pMovedReferences = 0;
    }
}

#endif // GAME_CELL_MOVED_REFERENCES_H
