// The controls menu's handlers (MenuCtrls): opening and closing it, the buttons
// that switch to the other options menus, and the mouse sensitivity sliders.
#include <game/ui.h>
#include <game/game.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuCtrls;                 // 0x007d33e8

void UI_OpenControlsMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuCtrls);
        UI_BuildControlsMenu(pMenu);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)&ReturnTrueHandler, 0x20);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    UI_SetOptionsPage(2);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}

void UI_CloseControlsMenu() {
    if (g_pGame) g_pGame->SaveOptions();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
}

bool UI_CtrlsToVideo() {
    if (g_pGame) g_pGame->SaveOptions();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    UI_OpenVideoMenu();
    return true;
}

bool UI_CtrlsToAudio() {
    if (g_pGame) g_pGame->SaveOptions();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    UI_OpenAudioMenu();
    return true;
}

bool UI_CtrlsToPrefs() {
    if (g_pGame) g_pGame->SaveOptions();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    UI_OpenPrefsMenu();
    return true;
}

bool UI_CtrlsToGame() {
    if (g_pGame) g_pGame->SaveOptions();
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) delete pMenu;
    UI_OpenGameMenu(0);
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

bool UI_CtrlsConfirmEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005bc620

// Opens a yes/no message box; the answer goes to UI_CtrlsConfirmEvent.
bool UI_CtrlsAskConfirm() {
    UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sNotifyMessage66),
                 (const char*)g_pWorldController->GetGameSettingValue(GMST_sYes),
                 (const char*)g_pWorldController->GetGameSettingValue(GMST_sNo), 0);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    pMessage->SetProperty(g_idMenuMessage_on_result, (int)&UI_CtrlsConfirmEvent, 0x20);
    return true;
}
