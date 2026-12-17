// Small UI helpers: a typed property setter and a few close handlers.
#include <game/ui.h>
#include <game/debug.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuChooseClass;           // 0x007d2b58

extern UI_ID g_idMenuDialog;                // 0x007d3442

bool UI_CloseChooseClassMenu(Element* pSource) {
    if (pSource) {
        UI_ShowClassChoiceMenu();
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

void UI_RefreshSkillsMenu();
void UI_SetSkillsMenuContents(int iSkills, int iType);   // 0x0061dc00

bool UI_CloseCreateClassMenu(Element* pSource) {
    if (pSource) {
        UI_ShowClassChoiceMenu();
        Element* pMenu = UI_FindMenu(g_idMenuCreateClass);
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ClassPickerEvent(Element* pSource, int iB, int iC, int iD, int iE) {
    if (pSource) {
        UI_RefreshSkillsMenu();
        UI_SetSkillsMenuContents(iE, 0);
    }
    return true;
}

void UI_CloseStatReview();   // 0x0062cda0
void FUN_005a9150(int iA, int iB, int iC, int iD, int iE);

bool UI_WrappedPickerEvent(int iA, int iB, int iC, int iD, int iE) {
    UI_CloseStatReview();
    FUN_005a9150(iA, iB, iC, iD, iE);
    UI_ShowStatReviewMenu();
    return true;
}
