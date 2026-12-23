// DataHandler: marking the 3x3 around a cell before resuming the loader.
#include <windows.h>
#include <game/cell.h>
#include <game/critical_section.h>
#include <game/data_handler.h>
#include <game/debug.h>

extern int g_iBackgroundThreadPriority;   // 0x007c9b30

// True when an exterior grid position is buffered or in the current 3x3.
static inline bool IsGridInMemory(DataHandler* pHandler, int iX, int iY) {
    if (pHandler->IsExteriorCellBuffered(iX, iY)) return true;
    int iFirstX = pHandler->m_iCentralGridX - 1;
    int iFirstY = pHandler->m_iCentralGridY - 1;
    if (iX < iFirstX) return false;
    if (iX >= iFirstX + 3) return false;
    if (iY < iFirstY) return false;
    bool bIn = iY < iFirstY + 3;
    return bIn;
}

// True when the interior cell buffer holds the cell.
static inline bool IsInteriorCellBuffered(DataHandler* pHandler, Cell* pCell) {
    for (unsigned int i = 0; i < g_uiInteriorCellBufferSize; i++) {
        if (pHandler->m_ppInteriorCellBuffer[i] == pCell) return true;
    }
    return false;
}

// NOT MATCHING YET (0x00490350): 546 bytes against 548. This shape gives the
// original's blocks (the current-cell test jumping straight to the loaded
// branch, the other paths joining on a bool), but VC6 keeps that bool in a
// stack slot (the dead parameter's) where the original holds it in al and
// reloads ebx/ebp on each path, so the frame is one slot larger. Tried: one
// helper with returns (threads every path), a bool local with if/else, the
// arms swapped, ?: true for ||, the current-cell test inside the buffer
// helper, a wrapping helper, inline member helpers, counters declared first.
void DataHandler::PrepareGridAroundCell(Cell* pCell) {
    int iFirstX = pCell->GetExteriorGridX() - 1;
    int iFirstY = pCell->GetExteriorGridY() - 1;
    int x, y;
    for (x = 0; x < 3; x++) {
        for (y = 0; y < 3; y++) {
            Cell* pGridCell = m_pNonDynamicData->GetCellByGrid(iFirstX + x, iFirstY + y);
            if (!pGridCell) continue;
            if (!pGridCell->IsInterior()
                    ? IsGridInMemory(this, pGridCell->GetExteriorGridX(), pGridCell->GetExteriorGridY())
                    : m_pCurrentInteriorCell == pGridCell || IsInteriorCellBuffered(this, pGridCell)) {
                m_apExteriorCellData[x * 3 + y]->m_iLoadingState = 1;
                m_apExteriorCellData[x * 3 + y]->m_pCell = pGridCell;
            } else {
                m_apExteriorCellData[x * 3 + y]->m_iLoadingState = 2;
                m_apExteriorCellData[x * 3 + y]->m_pCell = pGridCell;
                pGridCell->GetOrCreateStaticObjectsRoot();
            }
        }
    }
    if (GetPrivateProfileIntA("General", "DontThreadLoad", 0, ".\\Morrowind.ini") == 1) return;
    m_pCriticalSection->Enter("TES::Resume_Thread");
    if (!m_bBackgroundThreadRunning) {
        SetThreadPriority(m_hBackgroundThread, g_iBackgroundThreadPriority);
        DebugTrace("Resuming Background Thread %d\n", m_hBackgroundThread);
        m_bUnknownB518 = false;
        m_bBackgroundThreadRunning = true;
        m_pCriticalSection->Leave();
        ResumeThread(m_hBackgroundThread);
        m_acUnknownB50C[0] = 1;
        return;
    }
    m_pCriticalSection->Leave();
    m_acUnknownB50C[0] = 1;
}
