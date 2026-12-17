// Scroll bar: reset the repeat timers, apply the pending step, then play the click sound.
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/audio_controller.h>
#include <game/sound.h>

extern UI_ID g_idPartScrollBar_timer;           // 0x007d8088
extern UI_ID g_idPartScrollBar_acceltimer;      // 0x007d7fcc

void UI_UpdateScrollBar(Element* pBar, int iA, int iB, int iC, Element* pArg);   // 0x00647a60

bool UI_ScrollBarTimerReset(Element* pElement, int iA, int iB, int iC, Element* pSource) {
    PropertyValue kTimer;
    kTimer.m_fFloat = -0.04f;
    pElement->SetProperty(g_idPartScrollBar_timer, kTimer, 2);
    PropertyValue kAccel;
    kAccel.m_fFloat = 1.0f;
    pElement->SetProperty(g_idPartScrollBar_acceltimer, kAccel, 2);
    UI_UpdateScrollBar(pElement, iA, iB, iC, pSource);
    g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
    return true;
}
