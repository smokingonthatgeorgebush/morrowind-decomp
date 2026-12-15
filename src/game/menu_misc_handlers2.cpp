// Small UI helpers: a typed property setter and a few close handlers.
#include <game/ui.h>
#include <game/debug.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuChooseClass;           // 0x007d2b58

void FUN_005b0870();
extern UI_ID g_idMenuDialog;                // 0x007d3442

bool UI_CloseChooseClassMenu(Element* pSource) {
    if (pSource) {
        FUN_005b0870();
        Element* pMenu = UI_FindMenu(g_idMenuChooseClass);
        if (pMenu) delete pMenu;
    }
    return true;
}

// Closes the dialog menu's mode request and traces the menu it was for.
void UI_TraceDialogMenuClose(Element* pMenu) {
    UI_SaveMenuPosition(pMenu, 0);
    UI_RequestMenuModeOff(g_idMenuDialog);
    DebugTrace();
    if (pMenu) DebugTrace(pMenu, UI_GetIDName(g_idMenuDialog));
}

extern UI_ID g_idMenuCreateClass;           // 0x007d3288

void FUN_0061db40();
void FUN_0061dc00(int iArg, int iUnknown);

bool UI_CloseCreateClassMenu(Element* pSource) {
    if (pSource) {
        FUN_005b0870();
        Element* pMenu = UI_FindMenu(g_idMenuCreateClass);
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ClassPickerEvent(Element* pSource, int iB, int iC, int iD, int iE) {
    if (pSource) {
        FUN_0061db40();
        FUN_0061dc00(iE, 0);
    }
    return true;
}

// NOT MATCHING YET (0x005b1530): opens the class message menu (stores its
// argument in a global, creates and builds the menu if needed, then lays it out
// twice). Everything matches except the stack cleanup: the original pops the
// builder's two arguments right after the call (`add esp,8`) and its next
// call's one (`add esp,4`) separately, while VC6 merges them into one
// `add esp,0xc`. Tried the builder and the next call as separate statements,
// and a bool return; not tried: other declarations for the second call.

void FUN_0062cda0();
void FUN_005a9150(int iA, int iB, int iC, int iD, int iE);
void FUN_0062ce60();

bool UI_WrappedPickerEvent(int iA, int iB, int iC, int iD, int iE) {
    FUN_0062cda0();
    FUN_005a9150(iA, iB, iC, iD, iE);
    FUN_0062ce60();
    return true;
}
