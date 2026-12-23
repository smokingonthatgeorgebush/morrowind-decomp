// DataHandler: moving the exterior grid by one cell.
#include <windows.h>
#include <game/critical_section.h>
#include <game/data_handler.h>
#include <game/debug.h>

void UI_DestroyLoadingMenu();   // 0x005deea0

// The counterpart of ResumeBackgroundThread, which the original inlines here.
static inline void SuspendBackgroundThread(DataHandler* pHandler) {
    pHandler->m_pCriticalSection->Enter("TES::Suspend_Thread");
    if (pHandler->m_bBackgroundThreadRunning) {
        DebugTrace("Suspending Background Thread %d\n", pHandler->m_hBackgroundThread);
        pHandler->m_bBackgroundThreadRunning = false;
        pHandler->m_pCriticalSection->Leave();
        SuspendThread((HANDLE)pHandler->m_hBackgroundThread);
        SetThreadPriority((HANDLE)pHandler->m_hBackgroundThread, g_iBackgroundThreadPriority);
    } else {
        pHandler->m_pCriticalSection->Leave();
    }
}

void DataHandler::ShiftExteriorGrid(int iDirection, int iCoord) {
    int iSlotX = 0;
    int iSlotY = 0;
    int iStepX = 0;
    int iStepY = 0;
    switch (iDirection) {
    case 1:
        iStepX = 1;
        m_iCentralGridY = iCoord;
        break;
    case 2:
        iSlotY = 2;
        iStepX = 1;
        m_iCentralGridY = iCoord;
        break;
    case 4:
        iStepY = 1;
        m_iCentralGridX = iCoord;
        break;
    case 8:
        iSlotX = 2;
        iStepY = 1;
        m_iCentralGridX = iCoord;
        break;
    }
    int iFirstX = m_iCentralGridX - 1;
    int iFirstY = m_iCentralGridY - 1;
    SuspendBackgroundThread(this);
    m_pNonDynamicData->CloseGameFiles();
    CountRecordsToLoad(0);
    for (int i = 3; i != 0; i--) {
        LoadCellIntoGrid(iSlotX, iSlotY, iFirstX + iSlotX, iFirstY + iSlotY);
        iSlotX += iStepX;
        iSlotY += iStepY;
    }
    unsigned int uiTotal = m_uiTotalRecords;
    if (!uiTotal || uiTotal < m_uiLoadedRecords) m_uiLoadedRecords = 0;
    if (uiTotal) {
        m_uiTotalRecords = 0;
        m_uiLoadedRecords = 0;
        UI_DestroyLoadingMenu();
    }
}
