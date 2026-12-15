// Menu handlers: the click sound, and ending invisibility.
#include <game/audio_controller.h>
#include <game/mobile.h>
#include <game/sound.h>
#include <game/ui.h>
#include <game/world_controller.h>

void FUN_0059c030();   // 0x0059c030
void FUN_0059e120();   // 0x0059e120

void UI_PlayMenuClick() {
    g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
}

bool UI_EndInvisibilityFromMenu() {
    FUN_0059c030();
    FUN_0059e120();
    ((MobileActor*)g_pWorldController->GetMobilePlayer())->RemoveInvisibility();
    return true;
}
