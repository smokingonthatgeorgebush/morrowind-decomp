// The alchemy menu (MenuAlchemy).
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuAlchemy;
void UI_ClearAlchemySelection();   // clears the alchemy selection
void UI_UpdateInventoryMenu(int iUnknown1, UI_ID id, int iUnknown2, int iUnknown3, int iUnknown4);

bool UI_CloseAlchemyMenu() {
    UI_ClearAlchemySelection();
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
    if (pMenu) delete pMenu;
    UI_UpdateInventoryMenu(0, (UI_ID)0x80C4, 0, 0, 0);
    UI_RequestMenuModeOff(g_idMenuAlchemy);
    UI_UpdateInventoryTiles();
    return true;
}
