// The weathers' destructors: each stops and forgets the looping sounds it
// started on the player.
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/sound.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>

static inline void StopPlayerSound(Sound* pSound) {
    if (pSound) {
        g_pDataHandler->RemoveSound(pSound, g_pWorldController->GetMobilePlayer()->m_pReference);
    }
}

static inline void RemovePlayerSound(Sound*& pSound) {
    if (pSound) {
        g_pDataHandler->RemoveSound(pSound, g_pWorldController->GetMobilePlayer()->m_pReference);
        pSound = 0;
    }
}

WeatherClear::~WeatherClear() {
    RemovePlayerSound(m_pSound);
}

WeatherCloudy::~WeatherCloudy() {
    RemovePlayerSound(m_pSound);
}

WeatherFoggy::~WeatherFoggy() {
    RemovePlayerSound(m_pSound);
}

WeatherOvercast::~WeatherOvercast() {
    RemovePlayerSound(m_pSound);
}

WeatherRain::~WeatherRain() {
    if (m_pThunderSound) {
        g_pDataHandler->RemoveSound(m_pThunderSound, g_pWorldController->GetMobilePlayer()->m_pReference);
    }
    m_pThunderSound = 0;
    if (m_pSound) {
        g_pDataHandler->RemoveSound(m_pSound, g_pWorldController->GetMobilePlayer()->m_pReference);
        m_pSound = 0;
    }
}

WeatherThunderstorm::~WeatherThunderstorm() {
    for (int i = 0; i < 4; ++i) {
        if (m_apThunderSounds[i] && m_apThunderSounds[i]->IsPlaying()) {
            m_apThunderSounds[i]->Stop();
        }
        m_apThunderSounds[i] = 0;
    }
    RemovePlayerSound(m_pRainSound);
    RemovePlayerSound(m_pSound);
}

WeatherAshstorm::~WeatherAshstorm() {
    RemovePlayerSound(m_pSound);
}

WeatherBlight::~WeatherBlight() {
    if (m_pSound) {
        Reference* pPlayer = g_pWorldController->GetMobilePlayer()->m_pReference;
        g_pDataHandler->RemoveSound(m_pSound, pPlayer);
        m_pSound = 0;
    }
}

WeatherSnow::~WeatherSnow() {
    RemovePlayerSound(m_pSound);
}

WeatherBlizzard::~WeatherBlizzard() {
    RemovePlayerSound(m_pSound);
}
