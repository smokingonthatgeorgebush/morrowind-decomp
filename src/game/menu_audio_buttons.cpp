// The buttons of the audio menu that close it (MenuAudio): each finds the menu,
// does what Game does before a menu goes away, deletes the menu and opens the
// next one.
#include <game/ui.h>
#include <game/game.h>
#include <game/world_controller.h>
#include <game/audio_controller.h>

extern UI_ID g_idMenuAudio;     // 0x007d265c
extern UI_ID g_idMenuAudio_MasterSlider;    // 0x007d259c
extern UI_ID g_idMenuAudio_VoiceSlider;     // 0x007d2640
extern UI_ID g_idMenuAudio_MusicSlider;     // 0x007d2624
extern UI_ID g_idMenuAudio_DetailSlider;    // 0x007d2674
extern UI_ID g_idMenuAudio_3DButton;        // 0x007d2572
extern UI_ID g_idPartScrollBar_current;     // 0x007d8078

void FUN_00637f60();
void FUN_005bc3d0();
void FUN_00601cd0();
void FUN_005fc540(int iUnknown);
void FUN_005a1e10();
void FUN_005a10d0(Element* pMenu);
void FUN_005ff260(int iUnknown);

void UI_CloseAudioMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
}

bool UI_AudioToGame() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_00637f60();
    return true;
}

bool UI_AudioToVideo() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_005bc3d0();
    return true;
}

bool UI_AudioToPrefs() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_00601cd0();
    return true;
}

bool UI_AudioToControls() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (g_pGame) g_pGame->FUN_004293a0();
    if (pMenu) delete pMenu;
    FUN_005fc540(0);
    return true;
}

bool UI_AudioMasterSlider() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pSlider = pMenu->FindChild(g_idMenuAudio_MasterSlider);
        PropertyKey kKey;
        kKey.m_id = g_idPartScrollBar_current;
        int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
        g_pWorldController->m_pAudioController->m_ucVolumeMaster = iValue;
        pMenu->PerformLayout(1);
        FUN_005a1e10();
    }
    return true;
}

bool UI_AudioVoiceSlider() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pSlider = pMenu->FindChild(g_idMenuAudio_VoiceSlider);
        PropertyKey kKey;
        kKey.m_id = g_idPartScrollBar_current;
        int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
        g_pWorldController->m_pAudioController->m_ucVolumeVoice = (unsigned char)((float)(iValue * 0.01f) * 250.0f);
        pMenu->PerformLayout(1);
    }
    return true;
}

bool UI_AudioDetailSlider() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pSlider = pMenu->FindChild(g_idMenuAudio_DetailSlider);
        PropertyKey kKey;
        kKey.m_id = g_idPartScrollBar_current;
        int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
        g_pWorldController->m_pAudioController->m_ucVolumeFootsteps = (unsigned char)((float)(iValue * 0.01f) * 250.0f);
        pMenu->PerformLayout(1);
    }
    return true;
}

// NOT MATCHING YET (0x005a20e0): the original keeps a second stack slot (the
// multiply is emitted after the audio controller is loaded and the call
// pushes through `push ecx` after `sub esp,8`); ours is 132 bytes against 136.
// Tried: a float local, a cast of the product to float, the plain expression.
bool UI_AudioMusicSlider() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pSlider = pMenu->FindChild(g_idMenuAudio_MusicSlider);
        PropertyKey kKey;
        kKey.m_id = g_idPartScrollBar_current;
        int iValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
        g_pWorldController->m_pAudioController->SetMusicVolume((float)(iValue * 0.01f));
        pMenu->PerformLayout(1);
    }
    return true;
}

bool UI_Audio3DButton() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pButton = pMenu->FindChild(g_idMenuAudio_3DButton);
        if (g_pWorldController->m_pAudioController->GetUnknown18()) {
            g_pWorldController->m_pAudioController->SetUnknown18(0);
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x313));
        } else {
            g_pWorldController->m_pAudioController->SetUnknown18(2);
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(0x312));
        }
        pMenu->PerformLayout(1);
    }
    return true;
}

void UI_OpenAudioMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuAudio);
        FUN_005a10d0(pMenu);
    }
    FUN_005ff260(3);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00727b50, 0x20);
}
