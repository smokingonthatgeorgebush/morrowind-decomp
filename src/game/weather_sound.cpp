// Weather::StopAmbientSound.
#include <game/sound.h>
#include <game/weather_controller.h>

void Weather::StopAmbientSound() {
    m_bSoundPlaying = false;
    if (m_pSound) {
        m_pSound->Stop();
        m_pSound->Release(0);
    }
}
