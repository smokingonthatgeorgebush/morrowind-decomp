// DataHandler: waiting for the background loading thread.
#include <windows.h>
#include <game/actor_animation_controller.h>
#include <game/data_handler.h>
#include <game/game.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

bool UI_SetLoadingFill(float fPercent);   // 0x005def50
void UI_DestroyLoadingMenu();             // 0x005deea0
extern int g_iBackgroundThreadPriority;   // 0x007c9b30

// The edge flag of a border position of the background grid.
static inline int GetBorderEdge(int iX, int iY) {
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

void DataHandler::WaitForBackgroundThread(int iMode, int iUnused) {
    m_acUnknownB50C[1] = 1;
    bool bShowLoading = false;
    int iCount = 0;
    int x, y;
    m_acUnknownB524[0] = 0;
    if (m_bBackgroundThreadRunning && !m_bUnknownB518 && iMode) {
        ((PlayerAnimationController*)g_pWorldController->GetMobilePlayer()->GetAnimationController())->UpdateCameraPosition();
        g_pWorldController->m_kArmCamera.m_spRoot->Update(0.0f, false, true);
        g_pWorldController->m_kWorldCamera.m_spCameraRoot->Update(0.0f, false, true);
        g_pWorldController->m_kArmCamera.m_spCameraRoot->Update(0.0f, false, true);
        g_pGame->RenderNextFrame(1);
        g_pGame->RenderNextFrame(1);
        bShowLoading = true;
        if (iMode == 2) {
            for (x = 0; x < 3; x++) {
                for (y = 0; y < 3; y++) {
                    if (m_apExteriorCellData[x * 3 + y]->m_iLoadingState) iCount++;
                }
            }
        } else {
            for (x = 0; x < 5; x++) {
                for (y = 0; y < 5; y++) {
                    if ((x == 0 || y == 0 || x == 4 || y == 4) && (GetBorderEdge(x, y) & g_cGridEdgesKept)) iCount++;
                }
            }
        }
        if (m_pNonDynamicData) UI_ShowLoadingMenu((const char*)g_pWorldController->GetGameSettingValue(0x255), 0.0f);
        m_acUnknownB524[0] = 1;
    }
    SetThreadPriority(m_hBackgroundThread, THREAD_PRIORITY_NORMAL);
    if (m_bBackgroundThreadRunning) {
        do {
            if (bShowLoading) {
                int iLoaded = 0;
                if (iMode == 2) {
                    for (x = 0; x < 3; x++) {
                        for (y = 0; y < 3; y++) {
                            if (m_apExteriorCellData[x * 3 + y]->m_iLoadingState == 1) iLoaded++;
                        }
                    }
                } else {
                    for (x = 0; x < 5; x++) {
                        for (y = 0; y < 5; y++) {
                            if (x == 0 || y == 0 || x == 4 || y == 4) {
                                ExteriorCellData* pData = m_apBackgroundLoadExteriorCellData[x * 5 + y];
                                if ((GetBorderEdge(x, y) & g_cGridEdgesKept) && pData->m_iLoadingState == 1) iLoaded++;
                            }
                        }
                    }
                }
                g_pGame->RenderNextFrame(0);
            }
            Sleep(100);
        } while (m_bBackgroundThreadRunning);
        Sleep(20);
    }
    SetThreadPriority(m_hBackgroundThread, g_iBackgroundThreadPriority);
    if (bShowLoading) {
        UI_SetLoadingFill(100.0f);
        g_pGame->RenderNextFrame(0);
        UI_DestroyLoadingMenu();
    }
    m_acUnknownB50C[1] = 0;
}
