// The alchemy menu (MenuAlchemy).
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuAlchemy;
void FUN_0059ba70();   // clears the alchemy selection
void FUN_005d1ad0(int iUnknown1, UI_ID id, int iUnknown2, int iUnknown3, int iUnknown4);

bool UI_CloseAlchemyMenu() {
    FUN_0059ba70();
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
    if (pMenu) delete pMenu;
    FUN_005d1ad0(0, (UI_ID)0x80C4, 0, 0, 0);
    UI_RequestMenuModeOff(g_idMenuAlchemy);
    UI_UpdateInventoryTiles();
    return true;
}
