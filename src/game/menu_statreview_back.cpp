// Stat review menu: hide it and open the next character generation step.
#include <game/ui.h>

extern UI_ID g_idMenuStatReview;                // 0x007d6f1e
extern UI_ID g_idMenuService;                   // 0x007d5f92
extern UI_ID g_idMenuTopic;                     // 0x007d75c4

void UI_RefreshRaceSexMenu();   // 0x0060bcb0
void UI_OpenBirthSignMenu();   // 0x005aaa20

bool UI_StatReviewBackA() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->SetFlag57F2(0);
        pMenu->PerformLayout(1);
    }
    UI_ShowClassChoiceMenu();
    return true;
}

bool UI_StatReviewBackB() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->SetFlag57F2(0);
        pMenu->PerformLayout(1);
    }
    UI_RefreshRaceSexMenu();
    return true;
}

bool UI_StatReviewBackC() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->SetFlag57F2(0);
        pMenu->PerformLayout(1);
    }
    UI_OpenBirthSignMenu();
    return true;
}

void UI_CloseServiceMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuService);
    if (pMenu) delete pMenu;
}

void UI_CloseTopicMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuTopic);
    if (pMenu) {
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
}
