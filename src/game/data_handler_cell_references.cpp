// DataHandler: setting up the references of a cell being loaded.
#include <game/cell.h>
#include <game/data_handler.h>
#include <ni/NiNode.h>

extern float g_fInteriorLowestZ;   // 0x007b217c

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    case 2: return pCell->GetTemporaryRefs();
    }
    return 0;
}

// The full setup visits the lists in another order.
static inline ReferenceList* GetSetupList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return pCell->GetTemporaryRefs();
    case 2: return &pCell->m_kActors;
    }
    return 0;
}

// The fast path for a cell that is already buffered: its references only
// need their cell setup again.
static inline void ResetupCellReferences(DataHandler* pHandler, NiNode* pStatics, NiNode* pPicks, Cell* pCell) {
    if (pPicks) pPicks->Update(0.0f, false, true);
    if (pStatics) pStatics->Update(0.0f, false, true);
    g_fInteriorLowestZ = 3.4028235e38f;
    for (int i = 0; i < 3; i++) {
        ReferenceList* pList = GetReferenceList(pCell, i);
        if (!pList) continue;
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference))
            pHandler->SetupReferenceInCell(pReference);
    }
}

void DataHandler::SetupCellReferences(NiNode* pStatics, NiNode* pPicks, Cell* pCell) {
    int iCorpses = pCell->UpdateCorpses();
    unsigned int i;
    if (pCell->IsInterior()) {
        for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
            if (m_ppInteriorCellBuffer[i] == pCell) {
                if (iCorpses) break;
                ResetupCellReferences(this, pStatics, pPicks, pCell);
                return;
            }
        }
    } else {
        for (i = 0; i < g_uiExteriorCellBufferSize; i++) {
            if (m_ppExteriorCellBuffer[i] == pCell) {
                if (iCorpses) break;
                ResetupCellReferences(this, pStatics, pPicks, pCell);
                return;
            }
        }
    }
    g_fInteriorLowestZ = 3.4028235e38f;
    for (int iList = 0; iList < 3; iList++) {
        ReferenceList* pList = GetSetupList(pCell, iList);
        if (pList) {
            for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference))
                AttachReferenceToCellRoots(pReference, pStatics, pPicks, 0);
        }
        UpdateSounds();
    }
}
