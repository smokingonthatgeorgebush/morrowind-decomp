// DataHandler: making room in the exterior cell buffer.
#include <game/cell.h>
#include <game/data_handler.h>

// The edge flag of a background-grid position.
static inline int GetGridEdge(int iX, int iY) {
    if (iX == 0) {
        if (iY == 0) return 0x10;
        return iY == 4 ? 0x20 : 4;
    }
    if (iX == 4) {
        if (iY == 0) return 0x40;
        return iY == 4 ? 0x80 : 8;
    }
    if (iY == 0) return 1;
    return iY == 4 ? 2 : 0;
}

// NOT MATCHING YET (0x0048fa00): 653 bytes against 642. The original reloads
// this (spilled) on the loop's back edge just before jumping to the top and
// keeps the cell's first null test in eax; ours reloads it at the top of the
// loop and moves the cell into ecx. Tried a combined condition, separate
// breaks, a single exit with continue, the second null test through the
// array element (which keeps it, as in the original), and coordinate locals.
bool DataHandler::ReleaseOldestExteriorCell(bool bOnlyWhenFull) {
    unsigned int i;
    int x, y;
    if (bOnlyWhenFull) {
        for (i = 9; i < g_uiExteriorCellBufferSize; i++) {
            if (!m_ppExteriorCellBuffer[i]) return false;
        }
    }
    int iFound = -1;
    for (i = 9; i < g_uiExteriorCellBufferSize; i++) {
        Cell* pCell = m_ppExteriorCellBuffer[i];
        if (!pCell) continue;
        for (x = 0; x < 5; x++) {
            for (y = 0; y < 5; y++) {
                if (m_apBackgroundLoadExteriorCellData[x * 5 + y]->m_pCell == pCell) goto Found;
            }
        }
        continue;
    Found:
        ExteriorCellData* pData = m_apBackgroundLoadExteriorCellData[x * 5 + y];
        if (!pData || !pData->m_pCell) continue;
        if (!(GetGridEdge(x, y) & g_cGridEdgesKept) || !m_apBackgroundLoadExteriorCellData[x * 5 + y]->m_pCell) {
            iFound = i;
            break;
        }
        int iGridX = pData->m_pCell->GetExteriorGridX() + (2 - m_iCentralGridX);
        int iGridY = pData->m_pCell->GetExteriorGridY() + (2 - m_iCentralGridY);
        if (iGridX != x || iGridY != y) {
            iFound = i;
            break;
        }
    }
    if (iFound == -1) return false;
    m_pNonDynamicData->ReleaseCell(m_ppExteriorCellBuffer[iFound]);
    Cell* pReleased = m_ppExteriorCellBuffer[iFound];
    for (x = 0; x < 5; x++) {
        for (y = 0; y < 5; y++) {
            if (m_apBackgroundLoadExteriorCellData[x * 5 + y]->m_pCell == pReleased) goto Release;
        }
    }
    goto Shift;
Release:
    if (m_apBackgroundLoadExteriorCellData[x * 5 + y]) g_ucGridEdgesLoading &= ~GetGridEdge(x, y);
Shift:
    m_acUnknownB50C[0] = 1;
    for (i = iFound; i < g_uiExteriorCellBufferSize - 1; i++) m_ppExteriorCellBuffer[i] = m_ppExteriorCellBuffer[i + 1];
    m_ppExteriorCellBuffer[g_uiExteriorCellBufferSize - 1] = 0;
    return true;
}
