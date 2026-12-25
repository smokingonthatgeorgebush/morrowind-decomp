// Menu handlers: the click sound, and ending invisibility.
#include <game/audio_controller.h>
#include <game/mobile.h>
#include <game/sound.h>
#include <game/ui.h>
#include <game/world_controller.h>

void AttemptPotionBrew();   // 0x0059c030
void UI_RefreshAlchemyMenu();   // 0x0059e120

void UI_PlayMenuClick() {
    g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
}

bool UI_EndInvisibilityFromMenu() {
    AttemptPotionBrew();
    UI_RefreshAlchemyMenu();
    ((MobileActor*)g_pWorldController->GetMobilePlayer())->RemoveInvisibility();
    return true;
}
