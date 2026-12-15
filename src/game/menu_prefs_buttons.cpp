// The preferences menu's handlers (MenuPrefs): opening and closing it, the
// buttons that switch to the other options menus, the on/off toggles and the
// AI distance slider.
#include <game/ui.h>
#include <game/game.h>
#include <game/world_controller.h>
#include <game/mob_manager.h>

extern UI_ID g_idMenuPrefs;                 // 0x007d522c
extern UI_ID g_idMenuPrefs_Aislider;        // 0x007d512c
extern UI_ID g_idPartScrollBar_current;     // 0x007d8078

void FUN_00600fd0(Element* pMenu);
void FUN_005ff260(int iUnknown);
void FUN_00637f60();
void FUN_005bc3d0();
void FUN_005fc540(int iUnknown);

void UI_OpenPrefsMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuPrefs);
        FUN_00600fd0(pMenu);
    }
    FUN_005ff260(0);
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00727b50, 0x20);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}

void UI_ClosePrefsMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
}

bool UI_PrefsToGame() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_00637f60();
    return true;
}

bool UI_PrefsToAudio() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    UI_OpenAudioMenu();
    return true;
}

bool UI_PrefsToVideo() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_005bc3d0();
    return true;
}

bool UI_PrefsToControls() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_005fc540(0);
    return true;
}

// The text of the on and off buttons are game settings 0x46 and 0x47.
bool UI_PrefsToggleQuickSaveWhenResting(Element* pButton) {
    if (pButton) {
        Element* pTop = pButton->GetTopLevelParent();
        pTop->TimingUpdate();
        if (g_pWorldController->m_bQuickSaveWhenResting) {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x47));
            g_pWorldController->m_bQuickSaveWhenResting = false;
        } else {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x46));
            g_pWorldController->m_bQuickSaveWhenResting = true;
        }
        pTop->PerformLayout(1);
    }
    return true;
}

bool UI_PrefsToggleUseBestAttack(Element* pButton) {
    if (pButton) {
        Element* pTop = pButton->GetTopLevelParent();
        pTop->TimingUpdate();
        if (g_pWorldController->m_bUseBestAttack) {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x47));
            g_pWorldController->m_bUseBestAttack = false;
        } else {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x46));
            g_pWorldController->m_bUseBestAttack = true;
        }
        pTop->PerformLayout(1);
    }
    return true;
}

// The cursor button: its texts are the other way round.
bool UI_PrefsToggleCursorOff(Element* pButton) {
    if (pButton) {
        Element* pTop = pButton->GetTopLevelParent();
        pTop->TimingUpdate();
        if (g_pWorldController->m_bCursorOff) {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x46));
            g_pWorldController->m_bCursorOff = false;
        } else {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x47));
            g_pWorldController->m_bCursorOff = true;
        }
        pTop->PerformLayout(1);
    }
    return true;
}

bool UI_PrefsToggleSubtitles(Element* pButton) {
    if (pButton) {
        Element* pTop = pButton->GetTopLevelParent();
        pTop->TimingUpdate();
        if (g_pWorldController->m_bShowSubtitles) {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x47));
            g_pWorldController->SetShowSubtitles(false);
        } else {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x46));
            g_pWorldController->SetShowSubtitles(true);
        }
        pTop->PerformLayout(1);
    }
    return true;
}

// NOT MATCHING YET (0x00602170): 125 bytes against 129; the original has one
// more stack slot (the frame is `sub esp,8`, ours `push ecx`). Tried: the menu
// lookup as its own statement, a local for the scale, reloading the controller.
bool UI_PrefsAISlider() {
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    Element* pSlider = pMenu->FindChild(g_idMenuPrefs_Aislider);
    PropertyKey kKey;
    kKey.m_id = g_idPartScrollBar_current;
    int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
    g_pWorldController->m_fAIDistanceScale = iValue * 0.01f;
    g_pWorldController->m_pMobManager->m_pProcessManager->SetAIDistanceScale(g_pWorldController->m_fAIDistanceScale);
    return true;
}
