// The options menu (MenuOptions, the "game" menu of the options screens):
// closing and hiding it, returning to the last options page, and the quit
// confirmation. Also the persuasion menu's close handlers.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuOptions;               // 0x007d4f10
extern UI_ID g_idMenuMessage;               // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;     // 0x007d4964
extern UI_ID g_idMenuPersuasion;            // 0x007d5050
extern UI_ID g_idMenuDialog;                // 0x007d3442
extern int g_i7D5000;                       // 0x007d5000: the options page last shown

void FUN_005fcb30(Element* pMenu);
void FUN_005dcfe0();
void FUN_005f1aa0(const char* pcText, const char* pcYes, const char* pcNo, int iUnknown);
bool UI_OptionsQuitConfirmEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005fdfa0

void UI_CloseOptionsMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuOptions);
    if (pMenu) {
        pMenu->RemoveProperty((Property)0xFFFF8047);
        FUN_005fcb30(pMenu);
        delete pMenu;
    }
}

void UI_HideOptionsMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuOptions);
    if (pMenu) pMenu->HideWithEvent(true);
}

bool UI_OptionsReturn() {
    g_pWorldController->m_pMenuController->FUN_005984c0();
    Element* pMenu = UI_FindMenu(g_idMenuOptions);
    if (pMenu) pMenu->HideWithEvent(true);
    FUN_005dcfe0();
    return true;
}

// Hides the options menu and opens the page that was shown last.
bool UI_OptionsToLastPage() {
    g_pWorldController->m_pMenuController->FUN_005984c0();
    Element* pMenu = UI_FindMenu(g_idMenuOptions);
    if (pMenu) pMenu->HideWithEvent(true);
    if (g_i7D5000 == 0) {
        UI_OpenPrefsMenu();
        return true;
    }
    if (g_i7D5000 == 1) {
        UI_OpenVideoMenu();
        return true;
    }
    if (g_i7D5000 == 2) {
        UI_OpenControlsMenu();
        return true;
    }
    UI_OpenAudioMenu();
    return true;
}

bool UI_OptionsAskQuit() {
    g_pWorldController->m_pMenuController->FUN_005984c0();
    FUN_005f1aa0((const char*)g_pWorldController->GetGameSettingValue(0x264),
                 (const char*)g_pWorldController->GetGameSettingValue(0x44),
                 (const char*)g_pWorldController->GetGameSettingValue(0x45), 0);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    pMessage->SetProperty(g_idMenuMessage_on_result, (int)&UI_OptionsQuitConfirmEvent, 0x20);
    return true;
}

void UI_ClosePersuasionMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuPersuasion);
    if (pMenu) delete pMenu;
    Element* pDialog = UI_FindMenu(g_idMenuDialog);
    if (pDialog) FUN_00727b50(pDialog, 0, 0, 0, pDialog);
}

bool UI_ClosePersuasionMenuEvent() {
    Element* pMenu = UI_FindMenu(g_idMenuPersuasion);
    if (pMenu) delete pMenu;
    Element* pDialog = UI_FindMenu(g_idMenuDialog);
    if (pDialog) FUN_00727b50(pDialog, 0, 0, 0, pDialog);
    return true;
}
