// The controls menu's handlers (MenuCtrls): opening and closing it, the buttons
// that switch to the other options menus, and the mouse sensitivity sliders.
#include <game/ui.h>
#include <game/game.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuCtrls;                 // 0x007d33e8

void FUN_005bb9f0(Element* pMenu);
void FUN_005ff260(int iUnknown);
void FUN_00637f60();
void FUN_005fc540(int iUnknown);

void UI_OpenControlsMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuCtrls);
        FUN_005bb9f0(pMenu);
        pMenu->SetProperty((Property)0xFFFF8036, (int)&UI_AlchemyMenuEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8037, (int)&UI_AlchemyMenuEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00727b50, 0x20);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    FUN_005ff260(2);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}

void UI_CloseControlsMenu() {
    if (g_pGame) g_pGame->FUN_004293a0();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
}

bool UI_CtrlsToVideo() {
    if (g_pGame) g_pGame->FUN_004293a0();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    FUN_00637f60();
    return true;
}

bool UI_CtrlsToAudio() {
    if (g_pGame) g_pGame->FUN_004293a0();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    UI_OpenAudioMenu();
    return true;
}

bool UI_CtrlsToPrefs() {
    if (g_pGame) g_pGame->FUN_004293a0();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    UI_OpenPrefsMenu();
    return true;
}

bool UI_CtrlsToGame() {
    if (g_pGame) g_pGame->FUN_004293a0();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    FUN_005fc540(0);
    return true;
}

extern UI_ID g_idPartScrollBar_current;     // 0x007d8078

// The two sensitivity sliders scale (value + 1) by 0.001 and never go below it.
bool UI_CtrlsMouseSensitivitySlider(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSlider) {
    PropertyKey kKey;
    kKey.m_id = g_idPartScrollBar_current;
    int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
    g_pWorldController->m_fMouseSensitivity = (iValue + 1.0f) * 0.001f;
    if (g_pWorldController->m_fMouseSensitivity < 0.001f)
        g_pWorldController->m_fMouseSensitivity = 0.001f;
    return true;
}

bool UI_CtrlsHorzSensitivitySlider(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSlider) {
    PropertyKey kKey;
    kKey.m_id = g_idPartScrollBar_current;
    int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
    g_pWorldController->m_fHorzSensitivity = (iValue + 1.0f) * 0.001f;
    if (g_pWorldController->m_fHorzSensitivity < 0.001f)
        g_pWorldController->m_fHorzSensitivity = 0.001f;
    return true;
}

extern UI_ID g_idMenuMessage;               // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;     // 0x007d4964

void FUN_005f1aa0(const char* pcText, const char* pcYes, const char* pcNo, int iUnknown);
bool UI_CtrlsConfirmEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005bc620

// Opens a yes/no message box; the answer goes to UI_CtrlsConfirmEvent.
bool UI_CtrlsAskConfirm() {
    FUN_005f1aa0((const char*)g_pWorldController->GetGameSettingValue(0x23F),
                 (const char*)g_pWorldController->GetGameSettingValue(0x44),
                 (const char*)g_pWorldController->GetGameSettingValue(0x45), 0);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    pMessage->SetProperty(g_idMenuMessage_on_result, (int)&UI_CtrlsConfirmEvent, 0x20);
    return true;
}
