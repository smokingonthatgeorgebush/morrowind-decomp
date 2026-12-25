// Opens the class choice menu.
#include <game/ui.h>

extern UI_ID g_idMenuClassChoice;               // 0x007d2ce0

void UI_BuildClassChoiceMenu(Element* pMenu);   // 0x005b04c0

void UI_OpenClassChoiceMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuClassChoice);
        UI_BuildClassChoiceMenu(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)&ReturnTrueHandler, 0x20);
    pMenu->PerformLayout(1);
    pMenu = UI_FindMenu(g_idMenuClassChoice);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
    UI_RequestMenuModeOn(g_idMenuClassChoice);
}
