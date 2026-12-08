// UI_ShowLoadingMenu.
#include <game/game.h>
#include <game/mouse_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x005ded20): the original also stores the fill amount to a
// stack slot before passing it (362 bytes against 369).
// Retried with the inline-getter idiom: an inline setter helper, the int
// overload through getters, a helper returning the PropertyValue and an extra
// local all give the same 362 bytes.
void UI_ShowLoadingMenu(const char* pcText, int iProgress) {
    g_bLoadingMenuShown = true;
    if (g_pGame->m_pLoadScreenManager->IsBusy()) return;
    Element* pMenu = UI_FindMenu(g_idMenuLoading);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuLoading);
        g_pWorldController->m_pMenuController->HideAllMenus();
    }
    UI_SetupLoadingMenu(pMenu);
    pMenu->TimingUpdate();
    Element* pLabel = pMenu->FindChild(g_idMenuLoading_label);
    if (pLabel) pLabel->SetText(pcText);
    Element* pFill = pMenu->FindChild(g_idMenuLoading_fill);
    if (pFill) {
        PropertyValue kValue;
        kValue.m_iInteger = iProgress;
        pFill->SetProperty((Property)g_idPartFillbar_current, kValue, 2);
    }
    pMenu->PerformLayout(1);
    if (UI_FindHelpLayerMenu(g_idMenuNotify3)) {
        pMenu->m_fAbsolutePositionAlignX = 0.5f;
        pMenu->m_fAbsolutePositionAlignY = 0.5f;
    } else if (!g_pWorldController->m_bFlagMenuMode && g_pWorldController->m_pMenuController->IsHudVisible()) {
        Element* pHud = UI_FindMenu(g_idMenuMulti);
        if (pHud && pHud->FindChild(g_idMenuMulti_button_info)) {
            pMenu->m_fAbsolutePositionAlignX = 0.87f;
            pMenu->m_fAbsolutePositionAlignY = 0.91f;
        }
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    g_pWorldController->m_pMouseController->SetCursor(-1, 0);
}
