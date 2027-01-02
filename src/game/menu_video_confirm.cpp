// Applies the resolution picked in the video menu. The function names that the
// reference does not give are working names.
#include <stdio.h>
#include <game/game.h>
#include <game/load_screen_manager.h>
#include <game/shadow_manager.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiRenderer.h>

extern UI_ID g_idMenuVideo;                      // 0x007d7718
extern UI_ID g_idMenuVideo_savelistselection;    // 0x007d76b6
extern Element* g_pVideoModeSelected;            // 0x007d7778: working name

int UI_GetMessageBoxButton();                    // 0x005f2160
void UI_SetPartSelectState1(Element* pElement, int iUnknown);    // 0x0064caa0
void UI_SetPartSelectState4(Element* pElement, int iUnknown);    // 0x0064cb20
void UpdateTextSelectColorForState(Element* pElement, Property eProperty, int iA, int iB, Element* pSource);   // 0x0064cb60

bool UI_VideoConfirmEvent(Element* pElement, int iEvent, int iA, int iB, Element* pSource) {   // 0x006383e0
    if (!UI_GetMessageBoxButton()) {
        Element* pMenu = UI_FindMenu(g_idMenuVideo);
        PropertyKey kKey;
        kKey.m_id = g_idMenuVideo_savelistselection;
        Element* pChoice = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pMenu) {
            pMenu->TimingUpdate();
            const char* pcText = pChoice->GetText();
            int iHeight = 0;
            int iWidth = 0;
            sscanf(pcText, "%d x %d", &iWidth, &iHeight);
            if (iHeight == g_pWorldController->m_iViewHeight && iWidth == g_pWorldController->m_iViewWidth) return false;
            g_pWorldController->m_iViewHeight = iHeight;
            g_pWorldController->m_iViewWidth = iWidth;
            g_pWorldController->m_iBitDepth = 32;
            g_pGame->m_pLoadScreenManager->LockMovie();
            g_pGame->ChangeResolution(g_pWorldController->m_iViewWidth,
                g_pWorldController->m_iViewHeight, g_pWorldController->m_iBitDepth);
            if (!((g_pWorldController->m_pRenderer->GetCapabilityFlags() & 0x80) > 0)) {
                g_pWorldController->m_abFlagUnknownE4[0] = 0;
                g_pWorldController->m_pShadowManager->SetUseRealtimeShadows(false);
            }
            if (g_pWorldController->m_pRenderer) g_pWorldController->m_pRenderer->SetRenderTarget(0);
            g_pGame->m_pLoadScreenManager->UnlockMovie();
            if (g_pVideoModeSelected) {
                UI_SetPartSelectState1(g_pVideoModeSelected, 0);
                UpdateTextSelectColorForState(g_pVideoModeSelected, (Property)0, 0, 0, g_pVideoModeSelected);
            }
            g_pVideoModeSelected = pChoice;
            UI_SetPartSelectState4(pChoice, 0);
            pMenu->PerformLayout(true);
        }
    }
    return true;
}
