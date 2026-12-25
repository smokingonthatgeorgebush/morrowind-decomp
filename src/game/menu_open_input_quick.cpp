// Openers for the text input menu and the quick keys menu.
#include <game/ui.h>

extern UI_ID g_idMenuInput;                     // 0x007d37e0

void UI_BuildInputMenu(Element* pMenu);              // 0x005c7bf0
void UI_SetUpQuickMenu(Element* pMenu);              // 0x00606600

void UI_OpenInputMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuInput);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuInput);
    }
    UI_BuildInputMenu(pMenu);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}

void UI_OpenQuickMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuQuick);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuQuick);
        UI_SetUpQuickMenu(pMenu);
    }
    UI_RequestMenuModeOn(g_idMenuQuick);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
