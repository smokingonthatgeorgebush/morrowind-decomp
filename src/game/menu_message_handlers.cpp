// The message menu (MenuMessage) helpers, the map note edit menu's close
// handler and the main menu id lookup.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMessage;               // 0x007d492c
extern UI_ID g_idMenuMessage_brick_frame;   // 0x007d48e4
extern UI_ID g_idMenuMapNoteEdit;           // 0x007d4800
extern UI_ID g_idMenuStat;                  // 0x007d6b9c
extern UI_ID g_idMenuInventory;             // 0x007d3988
extern UI_ID g_idMenuMagic;                 // 0x007d431e
extern UI_ID g_idMenuMap;                   // 0x007d45f2
extern bool g_bMessageKeepMenuMode;         // 0x007d49e8

Element* UI_GetMessageBrickFrame() {
    Element* pMenu = UI_FindMenu(g_idMenuMessage);
    if (!pMenu) return 0;
    pMenu->TimingUpdate();
    return pMenu->FindChild(g_idMenuMessage_brick_frame);
}

void UI_RelayoutMessageMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMessage);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
}

void UI_CloseMessageMenu() {
    if (!g_bMessageKeepMenuMode) UI_RequestMenuModeOff(g_idMenuMessage);
    Element* pMenu = UI_FindMenu(g_idMenuMessage);
    if (pMenu) delete pMenu;
}

bool UI_CloseMapNoteEditMenu() {
    UI_FindMenu(g_idMenuMapNoteEdit);
    Element* pMenu = UI_FindMenu(g_idMenuMapNoteEdit);
    if (pMenu) {
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
        delete pMenu;
    }
    return true;
}

// Which of the four main menus an id belongs to: stats 0, inventory 1,
// magic 2, map 3 and anything else -1.
int UI_GetMainMenuIndex(UI_ID idMenu) {
    if (idMenu == g_idMenuStat) return 0;
    if (idMenu == g_idMenuInventory) return 1;
    if (idMenu == g_idMenuMagic) return 2;
    return idMenu == g_idMenuMap ? 3 : -1;
}

extern UI_ID g_idMenuMulti_magic_icon;        // 0x007d4b54

void FUN_005e45c0(Element* pOwner, int iEvent, int iData0, int iData1, Element* pChild);

bool UI_MultiMagicIconEvent(Element* pOwner, int iEvent, int iData0, int iData1) {
    FUN_005e45c0(pOwner, iEvent, iData0, iData1, pOwner->FindChild(g_idMenuMulti_magic_icon));
    return true;
}
