// DataHandler: finding an exterior cell near the player.
#include <windows.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/util.h>

Cell* DataHandler::GetExteriorCell(int iX, int iY) {
    int iColumn = iX - m_iCentralGridX + 1;
    int iRow = iY - m_iCentralGridY + 1;
    if (iColumn < 3 && iRow < 3 && iColumn >= 0 && iRow >= 0) {
        ExteriorCellData* pData = m_apExteriorCellData[iColumn * 3 + iRow];
        if (pData) {
            Cell* pCell = pData->m_pCell;
            if (pCell) return pCell;
        }
    }
    return m_pNonDynamicData->GetCellByGrid(iX, iY);
}

bool DataHandler::IsExteriorCellBuffered(int iX, int iY) {
    for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
        Cell* pCell = m_ppExteriorCellBuffer[i];
        if (pCell && pCell->GetExteriorGridX() == iX && m_ppExteriorCellBuffer[i]->GetExteriorGridY() == iY) return true;
    }
    return false;
}

void DataHandler::ClearInteriorCellBuffer(bool bKeepCurrent) {
    for (unsigned int i = 0; i < g_uiInteriorCellBufferSize; i++) {
        Cell* pCell = m_ppInteriorCellBuffer[i];
        if (pCell) {
            if (bKeepCurrent && m_pCurrentInteriorCell && pCell == m_pCurrentInteriorCell) continue;
            m_pNonDynamicData->ReleaseCell(pCell);
            m_ppInteriorCellBuffer[i] = 0;
        }
    }
}

void DataHandler::WaitForBackgroundThread() {
    if (m_bBackgroundThreadRunning) {
        m_bStopBackgroundThread = true;
        while (m_bBackgroundThreadRunning) {
            if (m_bBackgroundThreadAbort) break;
            if (m_iThreadSleepTime == -1) Sleep(4); else Sleep(m_iThreadSleepTime);
        }
    }
}

void UI_DestroyLoadingMenu();

void DataHandler::SetTotalRecords(unsigned int uiTotal, bool bFlag) {
    unsigned int uiOld = m_uiTotalRecords;
    if (!uiOld || uiOld < m_uiLoadedRecords) m_uiLoadedRecords = 0;
    if (uiOld != 0 || uiTotal != 0) {
        m_uiTotalRecords = uiTotal;
        if (!m_hBackgroundThread || uiTotal == 0) {
            m_uiLoadedRecords = 0;
            if (uiTotal == 0 && bFlag) UI_DestroyLoadingMenu();
        }
    }
}

// NOT MATCHING YET (0x0048a180): moves a cell to the end of the used part of the
// exterior cell buffer (shifting the later ones down). The original walks the
// second loop with a separate pointer induction variable (`lea edi,[i*4+4]`,
// `add edi,4`) and keeps the cell in ebp; ours indexes [edx+eax*4+4] and is 12
// bytes shorter. Tried: while/for/do forms, a separate j index, a walking
// Cell** pointer in the first loop.
void DataHandler::MoveExteriorCellToBufferEnd(Cell* pCell) {
    if (pCell) {
        int iLast = g_uiExteriorCellBufferSize - 1;
        int i = 0;
        for (; i < iLast; i++) {
            Cell* pEntry = m_ppExteriorCellBuffer[i];
            if (pEntry == pCell) break;
            if (!pEntry) return;
        }
        if (i < iLast) {
            int j = i;
            while (j < iLast) {
                Cell* pNext = m_ppExteriorCellBuffer[j + 1];
                if (!pNext) break;
                m_ppExteriorCellBuffer[j] = pNext;
                j++;
            }
            m_ppExteriorCellBuffer[j] = pCell;
        }
    }
}

void DataHandler::AddInteriorCellToBuffer(Cell* pCell) {
    unsigned int i;
    int j;
    for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
        if (m_ppInteriorCellBuffer[i] == pCell) goto Found;
    }
    for (j = g_uiInteriorCellBufferSize - 1; j >= 0; j--) {
        if (j == (int)g_uiInteriorCellBufferSize - 1 && m_ppInteriorCellBuffer[j]) m_pNonDynamicData->ReleaseCell(m_ppInteriorCellBuffer[j]);
        if (j) m_ppInteriorCellBuffer[j] = m_ppInteriorCellBuffer[j - 1];
        else m_ppInteriorCellBuffer[j] = 0;
    }
    m_ppInteriorCellBuffer[0] = pCell;
    return;
Found:
    for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
        if (m_ppInteriorCellBuffer[i] == pCell) goto Move;
    }
    return;
Move:
    for (; i != 0; i--) m_ppInteriorCellBuffer[i] = m_ppInteriorCellBuffer[i - 1];
    m_ppInteriorCellBuffer[0] = pCell;
}

IteratedList* DataHandler::GetCollisionReferenceList(const float* pfPosition, int* piCellX, int* piCellY) {
    m_iCollisionCellX = (FloatToInt(pfPosition[0]) >> 11) - (m_iCollisionGridOriginX << 2) + 16;
    m_iCollisionCellY = (FloatToInt(pfPosition[1]) >> 11) - (m_iCollisionGridOriginY << 2) + 16;
    *piCellX = m_iCollisionCellX;
    *piCellY = m_iCollisionCellY;
    if (m_iCollisionCellX >= 0 && m_iCollisionCellX < 48 && m_iCollisionCellY >= 0 && m_iCollisionCellY < 48) {
        return &m_aakCollisionReferenceGrid[m_iCollisionCellX][m_iCollisionCellY];
    }
    DebugTrace("TES::GetCollideList : object is outside of collision grid (%f, %f) -> (%d, %d) - should be in [0, %d), centercollide (%d, %d)",
        pfPosition[0], pfPosition[1], *piCellX, *piCellY, 48, m_iCollisionGridOriginX, m_iCollisionGridOriginY);
    return 0;
}

void* DataHandler::FindLandRenderData(void* pOwner) {
    if (pOwner) {
        int i, j;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                void** ppData = (void**)m_apBackgroundLoadExteriorCellData[i * 5 + j]->m_pLandRenderData;
                if (ppData && *ppData == pOwner) return ppData;
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                void** ppData = (void**)m_apExteriorCellData[i * 3 + j]->m_pLandRenderData;
                if (ppData && *ppData == pOwner) return ppData;
            }
        }
    }
    return 0;
}

// NOT MATCHING YET (0x0048a1f0): releases buffered exterior cells that are not
// the current interior cell nor inside the 3x3 around the player. The original
// keeps a redundant `test edi,edi` before the keep checks and lays the interior
// branch out after the exterior one (180 bytes against our 176). Tried:
// nested and continue forms, a goto to the loop end, exterior-first ordering,
// min-corner locals.
void DataHandler::ReleaseBufferedExteriorCells(bool bKeepNeeded) {
    for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
        Cell* pCell = m_ppExteriorCellBuffer[i];
        if (pCell) {
            if (bKeepNeeded && pCell) {
                if (!pCell->IsInterior()) {
                    int iY = pCell->GetExteriorGridY();
                    int iX = pCell->GetExteriorGridX();
                    if (!m_pCurrentInteriorCell) {
                        int iMinX = m_iCentralGridX - 1;
                        int iMinY = m_iCentralGridY - 1;
                        if (iX >= iMinX && iX < iMinX + 3 && iY >= iMinY && iY < iMinY + 3) continue;
                    }
                } else if (m_pCurrentInteriorCell == pCell) {
                    continue;
                }
            }
            m_pNonDynamicData->ReleaseCell(m_ppExteriorCellBuffer[i]);
            m_ppExteriorCellBuffer[i] = 0;
        }
    }
}

void DataHandler::ClearCollisionReferenceGrid() {
    for (int i = 0; i < 48; i++) {
        for (int j = 0; j < 48; j++) {
            m_aakCollisionReferenceGrid[i][j].RemoveAll();
        }
    }
}

void DataHandler::UnloadLoadedExteriorCells() {
    if (m_pNonDynamicData) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                ExteriorCellData* pData = m_apExteriorCellData[i * 3 + j];
                if (pData->m_iLoadingState == 1) pData->Unload();
            }
        }
    }
}
