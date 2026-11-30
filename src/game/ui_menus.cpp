// Opening and closing individual menus.
#include <game/debug.h>
#include <game/game.h>
#include <game/ui.h>

extern UI_ID g_idMenuRestWait;

bool UI_CloseRestMenu() {
    UI_RequestMenuModeOff(g_idMenuRestWait);
    Element* pMenu = UI_FindMenu(g_idMenuRestWait);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuRestWait));
        delete pMenu;
    }
    g_pGame->RenderNextFrame(1);
    return true;
}
