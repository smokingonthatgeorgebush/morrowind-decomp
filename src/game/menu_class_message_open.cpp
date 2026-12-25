// Opens the class message menu.
#include <game/ui.h>

extern UI_ID g_idMenuClassMessage;              // 0x007d2dcc
extern void* g_pClassMessageArg;                // 0x007d2e80

void UI_BuildClassMessageMenu(Element* pMenu);  // 0x005b1190

void UI_OpenClassMessageMenu(void* pArg) {
    g_pClassMessageArg = pArg;
    Element* pMenu = UI_FindMenu(g_idMenuClassMessage);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuClassMessage);
        UI_BuildClassMessageMenu(pMenu);
    }
    UI_RequestMenuModeOn(g_idMenuClassMessage);
    pMenu->TimingUpdate();
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)&ReturnTrueHandler, 0x20);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
