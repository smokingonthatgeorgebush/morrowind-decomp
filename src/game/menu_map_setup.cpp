// Map menu: builds the menu content the first time and installs its event handlers.
#include <game/ui.h>

extern UI_ID g_idMenuMap_panel;                 // 0x007d45ae
extern UI_ID g_idMenuMap_pane;                  // 0x007d4750
extern UI_ID g_idPartDragMenu_on_resizing;      // 0x007d7992

void UI_BuildMapMenu(Element* pMenu);              // 0x005e8de0
void UI_OnMapDestroy(Element*);                 // 0x005e9830
bool UI_MapMouseOver(Element*);                 // 0x005eb650
bool UI_HudResized(Element*);                   // 0x005f5c90
void UI_MapMenuLeaveMenuMode();                            // 0x005eddb0

void UI_SetupMapMenu(Element* pMenu) {
    if (!UI_RestoreSavedLayout(pMenu, g_idMenuMap, g_idMenuMap_panel, (short)g_idMenuMap_pane, UI_PROPERTY_NULL)) {
        UI_BuildMapMenu(pMenu);
    }
    pMenu->SetProperty(UI_PROPERTY_DESTROY, (int)&UI_OnMapDestroy, 8);
    pMenu->SetProperty(UI_PROPERTY_UPDATE, (int)&UI_MapMenuToggleEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_PRE_UPDATE, (int)&UI_MapMouseOver, 0x20);
    pMenu->SetProperty(UI_PROPERTY_DOUBLE_CLICK, (int)&UI_HudResized, 0x20);
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)&ReturnTrueHandler, 0x20);
    pMenu->SetProperty(UI_PROPERTY_LEAVE_MENU_MODE, (int)&UI_MapMenuLeaveMenuMode, 0x20);
    pMenu->SetProperty(g_idPartDragMenu_on_resizing, (int)&UI_MapMenuUpdateEvent, 0x20);
}
