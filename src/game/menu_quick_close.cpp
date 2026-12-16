// Closes the quick keys menu from its handler.
#include <game/ui.h>

extern UI_ID g_idMenuQuick;                     // 0x007d55cc

bool UI_CloseQuickMenu(Element* pElement, int iEvent, int iA, int iB, Element* pSource) {
    if (UI_FindMenu(g_idMenuQuick) && pSource) {
        Element* pMenu = UI_FindMenu(g_idMenuQuick);
        if (pMenu) {
            Element* pSave = UI_FindMenu(g_idMenuQuick);
            UI_SaveMenuPosition(pSave, 0);
            delete pMenu;
        }
        UI_RequestMenuModeOff(0);
    }
    return true;
}
