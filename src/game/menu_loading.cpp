// The loading menu (MenuLoading).
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuLoading;
extern bool DAT_007d4294;   // the loading menu is up

void UI_DestroyLoadingMenu() {
    DAT_007d4294 = false;
    g_pWorldController->m_pMenuController->LeaveLoadingMenuMode();
    Element* pMenu = UI_FindMenu(g_idMenuLoading);
    if (pMenu) delete pMenu;
}
