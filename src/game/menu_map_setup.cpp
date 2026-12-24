// Map menu: builds the menu content the first time and installs its event handlers.
#include <game/ui.h>

extern UI_ID g_idMenuMap;                       // 0x007d45f2
extern UI_ID g_idMenuMap_panel;                 // 0x007d45ae
extern UI_ID g_idMenuMap_pane;                  // 0x007d4750
extern UI_ID g_idPartDragMenu_on_resizing;      // 0x007d7992

bool UI_RestoreSavedLayout(Element* pElement, UI_ID idA, UI_ID idB, int iC, int iD);   // 0x00587970
void UI_BuildMapMenu(Element* pMenu);              // 0x005e8de0
void UI_OnMapDestroy(Element*);                 // 0x005e9830
bool UI_MapMenuToggleEvent(Element* pMenu);   // 0x005eb710
bool UI_MapMouseOver(Element*);                 // 0x005eb650
bool UI_HudResized(Element*);                   // 0x005f5c90
void FUN_005eddb0();                            // 0x005eddb0
bool UI_MapMenuUpdateEvent(Element* pMenu);   // 0x005ebc50

void UI_SetupMapMenu(Element* pMenu) {
    if (!UI_RestoreSavedLayout(pMenu, g_idMenuMap, g_idMenuMap_panel, (short)g_idMenuMap_pane, 0xFFFF80B4)) {
        UI_BuildMapMenu(pMenu);
    }
    pMenu->SetProperty((Property)0xFFFF8047, (int)&UI_OnMapDestroy, 8);
    pMenu->SetProperty((Property)0xFFFF8044, (int)&UI_MapMenuToggleEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8045, (int)&UI_MapMouseOver, 0x20);
    pMenu->SetProperty((Property)0xFFFF8038, (int)&UI_HudResized, 0x20);
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&ReturnTrueHandler, 0x20);
    pMenu->SetProperty((Property)0xFFFF8040, (int)&FUN_005eddb0, 0x20);
    pMenu->SetProperty(g_idPartDragMenu_on_resizing, (int)&UI_MapMenuUpdateEvent, 0x20);
}
