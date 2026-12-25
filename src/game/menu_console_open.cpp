// Opens the console menu.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuConsole;                   // 0x007d2ecc
extern UI_ID g_idMenuConsole_scroll_pane;       // 0x007d2eb4
extern UI_ID g_idMenuConsole_was_in_menu_mode;                 // 0x007d2ef0

void UI_BuildConsoleMenu(Element* pMenu);       // 0x005b1f60
void LoadMenuPosition(Element* pMenu, int iArg);    // 0x005972c0
void UI_ScrollSetCurrent(Element* pElement, int iValue);   // 0x00649da0
void OnConsoleMenuFocus(Element* pMenu, int iEvent, int iA, int iB, Element* pSource);   // 0x005b23e0

void UI_OpenConsoleMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuConsole);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuConsole);
        UI_BuildConsoleMenu(pMenu);
    }
    if (!g_pWorldController->m_bFlagMenuMode) {
        PropertyValue kValue;
        kValue.m_iInteger = (short)0x80BE;
        pMenu->SetProperty(g_idMenuConsole_was_in_menu_mode, kValue, 0x10);
        UI_RequestMenuModeOn(g_idMenuConsole);
    } else {
        PropertyValue kValue;
        kValue.m_iInteger = (short)0x80BD;
        pMenu->SetProperty(g_idMenuConsole_was_in_menu_mode, kValue, 0x10);
    }
    LoadMenuPosition(pMenu, 0);
    pMenu->SetVisible(true);
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    pMenu->TimingUpdate();
    Element* pPane = pMenu->FindChild(g_idMenuConsole_scroll_pane);
    UI_ScrollSetCurrent(pPane, 0x3FFFFFFF);
    pMenu->PerformLayout(1);
    OnConsoleMenuFocus(pMenu, UI_PROPERTY_NULL, 0, 0, pMenu);
}
