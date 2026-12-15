// Menu closers that trace the menu before deleting it.
#include <game/debug.h>
#include <game/ui.h>

extern UI_ID g_idMenuStat;                      // 0x007d6b9c
extern UI_ID g_idMenuMagic;                     // 0x007d431e
extern UI_ID g_idMenuQuick;                     // 0x007d55cc
extern UI_ID g_idMenuStatReview;                // 0x007d6f1e

void FUN_005aaa20();                            // 0x005aaa20
void FUN_005e1400(Element* pMenu);              // 0x005e1400
void FUN_00595270(int iArg);                    // 0x00595270

bool UI_CloseStatReviewThenNext() {
    Element* pMenu = UI_FindMenu(g_idMenuStatReview);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuStatReview));
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    FUN_005aaa20();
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
        FUN_005e1400(pMenu);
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
    FUN_00595270(0);
}
