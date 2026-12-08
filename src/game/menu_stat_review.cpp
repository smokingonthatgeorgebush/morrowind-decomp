// UI_ShowStatReviewMenu.
#include <game/debug.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

bool UI_ShowStatReviewMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    ((MobileActor*)g_pWorldController->GetMobilePlayer())->CalcDerivedStats(0);
    if (pMenu) {
        pMenu = UI_FindMenu(g_idMenuStatReview);
        if (pMenu) {
            DebugTrace(pMenu, UI_GetIDName(g_idMenuStatReview));
            UI_SaveMenuPosition(pMenu, 0);
            delete pMenu;
        }
    }
    pMenu = UI_FindMenu(g_idMenuStatReview);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuStatReview);
        UI_BuildStatReviewMenu(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->SetVisible(true);
    pMenu->PerformLayout(1);
    UI_RequestMenuModeOn(g_idMenuStatReview);
    UI_ScrollPane_UpdateScrollBars(pMenu);
    return UI_RequestMenuModeOn(g_idMenuStatReview);
}
