// Small menu handlers that set the text input focus or reset the input
// controller.
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/audio_controller.h>
#include <game/sound.h>

extern UI_ID g_idMenuSpellmaking;               // 0x007d698c
extern UI_ID g_idMenuSpellmaking_SpellName;     // 0x007d68b8
extern UI_ID g_idPartFillbar_current_screen;    // 0x007d7b20
extern UI_ID g_idPartFillbar_colorbar_ptr;      // 0x007d7a80
extern bool g_b7D207D;
void FUN_00647620(int iA, int iB, int iC, int iD, int iE);   // 0x00647620
void FUN_005d2400();                            // 0x005d2400                          // 0x007d207d

bool UI_FocusSpellmakingName() {
    Element* pMenu = UI_FindMenu(g_idMenuSpellmaking);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pMenu->FindChild(g_idMenuSpellmaking_SpellName);
    return true;
}

bool UI_ResetInputControllerEvents() {
    g_b7D207D = false;
    g_pWorldController->m_pMenuController->m_pMenuInputController->FUN_0058e9e0(1);
    g_pWorldController->m_pMenuController->m_pMenuInputController->FUN_0058e9e0(1);
    return true;
}



bool UI_FillbarScreenEvent(Element* pElement, UI_ID idProperty, int iC, unsigned char ucType) {
    if (ucType == 2 && idProperty == g_idPartFillbar_current_screen) {
        Element* pChild = pElement->FindChild(g_idPartFillbar_colorbar_ptr);
        pChild->GetProperty((Property)0xFFFF802B, 1, 0, 0);
        return true;
    }
    return false;
}

bool UI_PlayMenuClickAndForward(int iA, int iB, int iC, int iD, int iE) {
    g_b7D207D = true;
    g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
    FUN_00647620(iA, iB, iC, iD, iE);
    return true;
}
