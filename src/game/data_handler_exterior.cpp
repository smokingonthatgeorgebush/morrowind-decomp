// DataHandler: finding an exterior cell near the player.
#include <windows.h>
#include <game/cell.h>
#include <game/data_handler.h>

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
