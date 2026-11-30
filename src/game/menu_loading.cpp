// The loading menu.
#include <mw/common.h>
#include <game/ui_id.h>

class Element {
public:
    ~Element();
};
class MenuController {
public:
    void FUN_00596790();
};
class WorldController {
public:
    char m_pad000[0x2E4];
    MenuController* m_pMenuController;   // +0x2E4
};
extern WorldController* g_pWorldController;

extern UI_ID g_idMenuLoading;
extern bool DAT_007d4294;   // the loading menu is up
Element* UI_FindMenu(UI_ID id);

void UI_DestroyLoadingMenu() {
    DAT_007d4294 = false;
    g_pWorldController->m_pMenuController->FUN_00596790();
    Element* pMenu = UI_FindMenu(g_idMenuLoading);
    if (pMenu) delete pMenu;
}
