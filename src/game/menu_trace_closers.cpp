// Menu closers that trace the menu before deleting it.
#include <game/debug.h>
#include <game/ui.h>

void UI_ClearBirthSignLists(Element* pMenu);              // 0x005e1400

bool UI_CloseStatReviewThenNext() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuStatReview));
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    UI_OpenBirthSignMenu();
    return true;
}

void UI_CloseStatReview() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuStatReview));
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
}

void UI_CloseStatMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuStat));
        delete pMenu;
    }
}

void UI_CloseMagicMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuMagic));
        PropertyValue kNone;
        kNone.m_iInteger = (short)0x80B4;
        pMenu->SetProperty((Property)0xFFFF8047, kNone, 0x10);
        UI_ClearBirthSignLists(pMenu);
        delete pMenu;
    }
}

void UI_CloseQuickMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuQuick);
    if (pMenu) {
        Element* pSame = UI_FindMenu(g_idMenuQuick);
        UI_SaveMenuPosition(pSame, 0);
        delete pMenu;
    }
    UI_RequestMenuModeOff(0);
}
