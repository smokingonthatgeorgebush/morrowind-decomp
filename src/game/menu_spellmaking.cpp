// The spellmaking menu (MenuSpellmaking).
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSpellmaking;
extern UI_ID g_idMenuDialog;

bool UI_CloseSpellmakingMenu(int bClose) {
    if (bClose) {
        Element* pMenu = UI_FindMenu(g_idMenuSpellmaking);
        if (pMenu) {
            g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
            UI_SaveMenuPosition(pMenu, 0);
            delete pMenu;
            Element* pDialog = UI_FindMenu(g_idMenuDialog);
            if (pDialog) FUN_00727b50(pDialog, 0, 0, 0, pDialog);
        }
    }
    return true;
}
