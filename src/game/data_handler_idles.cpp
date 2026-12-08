// DataHandler updates over the references of the loaded cells.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/reference.h>

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    case 2: return pCell->GetTemporaryRefs();
    }
    return 0;
}

static inline void UpdateCellIdles(Cell* pCell) {
    for (int i = 0; i < 3; i++) {
        ReferenceList* pList = GetReferenceList(pCell, i);
        if (pList) {
            for (Reference* pReference = pList->GetHead(); pReference; pReference = pReference->GetNextInList()) {
                pReference->AnimIdleUpdate();
            }
        }
    }
}

void DataHandler::UpdateAllIdles() {
    if (m_pCurrentInteriorCell) {
        for (int i = 0; i < 3; i++) {
            ReferenceList* pList = 0;
            switch (i) {
            case 0: pList = &m_pCurrentInteriorCell->m_kPersistentRefs; break;
            case 1: pList = &m_pCurrentInteriorCell->m_kActors; break;
            case 2: pList = m_pCurrentInteriorCell->GetTemporaryRefs(); break;
            }
            if (pList) {
                for (Reference* pReference = pList->GetHead(); pReference; pReference = pReference->GetNextInList()) {
                    pReference->AnimIdleUpdate();
                }
            }
        }
    } else {
        for (int x = 0; x < 3; x++) {
            for (int y = 0; y < 3; y++) {
                ExteriorCellData* pData = m_apExteriorCellData[x * 3 + y];
                if (pData->m_iLoadingState == 1 && pData->m_pCell) UpdateCellIdles(pData->m_pCell);
            }
        }
    }
}

// NOT MATCHING YET (0x00485c50): eax and ecx are swapped in the neighbour cell
// lookup (4 bytes).
void DataHandler::UpdateAllLights() {
    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {
            ExteriorCellData* pData = m_apExteriorCellData[x * 3 + y];
            if (pData->m_iLoadingState != 1) continue;
            Cell* pCell = pData->m_pCell;
            if (!pCell) continue;
            for (int i = 0; i < 3; i++) {
                ReferenceList* pList = GetReferenceList(pCell, i);
                if (pList) {
                    for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
                        pReference->DetachDynamicLightFromAffectedNodes();
                    }
                }
            }
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (x + dx >= 0 && x + dx < 3 && y + dy >= 0 && y + dy < 3) {
                        Cell* pFrom = m_apExteriorCellData[(x + dx) * 3 + y + dy]->m_pCell;
                        if (pFrom) UpdateCellLighting(pCell, pFrom);
                    }
                }
            }
        }
    }
}
