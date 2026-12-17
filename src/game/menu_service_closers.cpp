// Closing the spells, training and travel service menus.
#include <game/ui.h>

extern UI_ID g_idMenuServiceSpells;   // 0x007d6208
extern UI_ID g_idMenuServiceTraining;   // 0x007d6300
extern UI_ID g_idMenuServiceTravel;   // 0x007d6330

bool UI_CloseSpellsServiceMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuServiceSpells);
    if (pMenu) delete pMenu;
    Element* pDialog = UI_FindMenu(g_idMenuDialog);
    UI_ReenableMenuDialog();
    if (pDialog) ReturnTrueHandler(pDialog, 0, 0, 0, pDialog);
    return true;
}

bool UI_CloseTrainingServiceMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuServiceTraining);
    if (pMenu) delete pMenu;
    Element* pDialog = UI_FindMenu(g_idMenuDialog);
    UI_ReenableMenuDialog();
    if (pDialog) ReturnTrueHandler(pDialog, 0, 0, 0, pDialog);
    return true;
}

bool UI_CloseTravelServiceMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuServiceTravel);
    if (pMenu) delete pMenu;
    Element* pDialog = UI_FindMenu(g_idMenuDialog);
    UI_ReenableMenuDialog();
    if (pDialog) ReturnTrueHandler(pDialog, 0, 0, 0, pDialog);
    return true;
}

