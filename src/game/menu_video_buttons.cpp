// The video menu's handlers (MenuVideo): opening and closing it and the
// buttons that switch to the other options menus.
#include <game/ui.h>
#include <game/game.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuVideo;                 // 0x007d7718

void FUN_006372a0(Element* pMenu);
void FUN_005ff260(int iUnknown);

void UI_OpenVideoMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuVideo);
        FUN_006372a0(pMenu);
        pMenu->SetProperty((Property)0xFFFF8036, (int)&UI_AlchemyMenuEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8037, (int)&UI_AlchemyMenuEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00727b50, 0x20);
    }
    pMenu->TimingUpdate();
    FUN_005ff260(1);
    UI_ScrollPane_UpdateScrollBars(pMenu);
    pMenu->PerformLayout(1);
}

void UI_CloseVideoMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
}

bool UI_VideoToAudio() {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    UI_OpenAudioMenu();
    return true;
}

bool UI_VideoToControls() {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    UI_OpenControlsMenu();
    return true;
}

bool UI_VideoToPrefs() {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    UI_OpenPrefsMenu();
    return true;
}

bool UI_VideoToGame() {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    UI_OpenGameMenu(0);
    return true;
}

extern UI_ID g_idPartScrollBar_current;     // 0x007d8078

// The gamma slider runs from 50 to 150 percent.
bool UI_VideoGammaSlider(Element* pSlider) {
    if (pSlider) {
        PropertyKey kKey;
        kKey.m_id = g_idPartScrollBar_current;
        int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
        g_pGame->SetGamma((iValue + 50.0f) * 0.01f);
    }
    return true;
}

extern UI_ID g_idMenuMessage;                   // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;         // 0x007d4964
extern UI_ID g_idMenuVideo_savelistselection;   // 0x007d76b6

void FUN_005f1aa0(const char* pcText, const char* pcYes, const char* pcNo, int iUnknown);
bool UI_VideoConfirmEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x006383e0

// Asks whether to change the video mode; the answer goes to UI_VideoConfirmEvent.
bool UI_VideoAskConfirm(Element* pOwner, int iEvent, int iData0, int iData1, int iSelection) {
    Element* pMenu = UI_FindMenu(g_idMenuVideo);
    FUN_005f1aa0((const char*)g_pWorldController->GetGameSettingValue(0x240),
                 (const char*)g_pWorldController->GetGameSettingValue(0x44),
                 (const char*)g_pWorldController->GetGameSettingValue(0x45), 0);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    pMessage->SetProperty(g_idMenuMessage_on_result, (int)&UI_VideoConfirmEvent, 0x20);
    pMenu->SetProperty(g_idMenuVideo_savelistselection, iSelection, 8);
    return true;
}
