// Opens the stat review menu.
#include <game/ui.h>

void UpdateScrollPaneScrollBars(Element* pMenu);

void UI_OpenStatReviewMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuStatReview);
        UI_BuildStatReviewMenu(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->SetFlag57F2(1);
    pMenu->PerformLayout(1);
    UI_RequestMenuModeOn(g_idMenuStatReview);
    UpdateScrollPaneScrollBars(pMenu);
}
