// DataHandler: counting the references the next grid cells will load.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_DestroyLoadingMenu();   // 0x005deea0

extern const int g_aaiBackgroundLoadOrder[25][2];   // 0x00789ff0
// How many cells of g_aaiBackgroundLoadOrder the 3x3 grid modes visit.
// Working name.
extern int g_iGridLoadCellCount;   // 0x007c9a94

// Starts or ends the loading bar for uiTotal records.
static inline void SetRecordsToLoad(DataHandler* pHandler, unsigned int uiTotal) {
    unsigned int uiOld = pHandler->m_uiTotalRecords;
    if (!uiOld || uiOld < pHandler->m_uiLoadedRecords) pHandler->m_uiLoadedRecords = 0;
    if (!uiOld && !uiTotal) return;
    pHandler->m_uiTotalRecords = uiTotal;
    if (!pHandler->m_hBackgroundThread || !uiTotal) {
        pHandler->m_uiLoadedRecords = 0;
        if (!uiTotal) {
            UI_DestroyLoadingMenu();
            return;
        }
    }
    if (!pHandler->m_bBackgroundThreadRunning)
        UI_ShowLoadingMenu((const char*)g_pWorldController->GetGameSettingValue(GMST_sLoadingMessage3), 0.0f);
}

void DataHandler::CountRecordsToLoad(int iMode) {
    unsigned int uiTotal = 0;
    int iFirstX = m_iCentralGridX - 1;
    int iFirstY = m_iCentralGridY - 1;
    int iCount = 25;
    if (iMode != 2) iCount = g_iGridLoadCellCount;
    iFirstX--;
    iFirstY--;
    for (int i = 0; i < iCount; i++) {
        int iX = g_aaiBackgroundLoadOrder[i][0];
        int iY = g_aaiBackgroundLoadOrder[i][1];
        Cell* pCell = m_pNonDynamicData->GetCellByGrid(iFirstX + iX, iY + iFirstY);
        switch (iMode) {
        case 0: {
            for (unsigned int j = 0; j < g_uiExteriorCellBufferSize; j++) {
                if (m_ppExteriorCellBuffer[j] == pCell) goto Next;
            }
            break;
        }
        case 1:
            if (iX == 0 || iX > 3 || iY == 0 || iY > 3) goto Next;
            if (!m_apExteriorCellData[(iX - 1) * 3 + iY - 1]) break;
            goto Next;
        case 2:
            if (m_apBackgroundLoadExteriorCellData[iX * 5 + iY]->m_iLoadingState != 2) goto Next;
            break;
        }
        if (pCell) {
            pCell->LoadAllReferences();
            uiTotal += pCell->GetReferenceCount();
        }
    Next:;
    }
    SetRecordsToLoad(this, uiTotal);
}
