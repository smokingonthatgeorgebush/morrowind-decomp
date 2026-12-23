// DataHandler: emptying the background-load grid.
#include <game/cell.h>
#include <game/data_handler.h>

// IsExteriorGridInMemory(iX, iY, false) and IsCellInMemory(pCell, false),
// which the original inlines here with the buffered-exterior test left as a
// call.
static inline bool GridInMemory(DataHandler* pHandler, int iX, int iY, bool bCurrentOnly) {
    if (bCurrentOnly) {
        if (pHandler->m_pCurrentInteriorCell) return false;
    } else if (pHandler->IsExteriorCellBuffered(iX, iY)) {
        return true;
    }
    int iFirstX = pHandler->m_iCentralGridX - 1;
    int iFirstY = pHandler->m_iCentralGridY - 1;
    if (iX < iFirstX) return false;
    if (iX >= iFirstX + 3) return false;
    if (iY < iFirstY) return false;
    bool bIn = iY < iFirstY + 3;
    return bIn;
}

static inline bool CellInMemory(DataHandler* pHandler, Cell* pCell, bool bCurrentOnly) {
    if (pCell) {
        if (!pCell->IsInterior()) {
            return GridInMemory(pHandler, pCell->GetExteriorGridX(), pCell->GetExteriorGridY(), bCurrentOnly);
        }
        if (pHandler->m_pCurrentInteriorCell == pCell) return true;
        if (!bCurrentOnly) {
            for (unsigned int i = 0; i < g_uiInteriorCellBufferSize; i++) {
                if (pHandler->m_ppInteriorCellBuffer[i] == pCell) return true;
            }
        }
    }
    return false;
}

// NOT MATCHING YET (0x0048eff0): 335 bytes against 360. The original keeps
// the inlined IsCellInMemory result as a bool in al (mov al,1 / xor al,al /
// setl, each exit reloading the grid pointer) and tests it once before the
// release; VC6 folds ours into the branches. Tried a bool local, a result
// variable in GridInMemory, an int return (materialises on the stack), the
// bCurrentOnly parameter passed through, ? true : false, and continue. A
// ?: of inline helpers (as in PrepareGridAroundCell) gives 373 bytes and moves
// the interior branch after the release.
void DataHandler::ClearBackgroundLoadGrid() {
    g_ucGridEdgesLoading = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            ExteriorCellData* pData = m_apBackgroundLoadExteriorCellData[i * 5 + j];
            if (pData->m_iLoadingState >= 2 && pData->m_iLoadingState <= 4) {
                Cell* pCell = pData->m_pCell;
                if (pCell && !CellInMemory(this, pCell, false)) m_pNonDynamicData->ReleaseCell(pCell);
            }
            m_apBackgroundLoadExteriorCellData[i * 5 + j]->m_iLoadingState = 0;
        }
    }
    m_acUnknownB50C[0] = 1;
    for (int k = 0; k < m_iExteriorCellDataBufferSize; k++) m_pExteriorCellDataBuffer[k].SetLand(0);
}
