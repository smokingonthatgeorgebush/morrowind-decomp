// Loading screen: sets the label text on the loading menu unless the load screen
// manager is busy.
#include <game/ui.h>
#include <game/game.h>

void UI_SetLoadingText(const char* pcText) {
    if (g_pGame->m_pLoadScreenManager->IsBusy()) return;
    Element* pMenu = UI_FindMenu(g_idMenuLoading);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pLabel = pMenu->Get58(g_idMenuLoading_label);
        if (pLabel) pLabel->SetText(pcText);
        pMenu->PerformLayout(1);
    }
}
