// The volume of the weathers' looping sounds during a change of weather.
#include <game/weather_update.h>

// Declares fStrength: how much of this weather there is.
#define GET_STRENGTH                                                                    \
    WeatherController* pController = g_pWorldController->m_pWeatherController;          \
    float fStrength = 0.0f;                                                             \
    if (GetCurrentIndex(pController) == m_iIndex) {                                     \
        if (GetNextIndex(pController) == -1) fStrength = 1.0f;                          \
        else fStrength = 1.0f - pController->GetTransitionScalar();                     \
    } else if (GetNextIndex(pController) == m_iIndex) {                                 \
        fStrength = pController->m_fTransitionScalar;                                   \
    }                                                                                   \
    CLAMP_0_TO_1(fStrength)

#define CLAMP_0_TO_1(fValue)                 \
    if (fValue < 0.0f) fValue = 0.0f;        \
    else if (fValue > 1.0f) fValue = 1.0f;

// Slows the sound on the way into the water and restores it on the way out.
#define CHANGE_PITCH_AT_SURFACE(pLoop)                                                                              \
    if (m_pController->m_bUnderwaterPitchbendState && !m_bWasUnderwater && g_pWorldController &&                    \
        g_pWorldController->m_pAudioController) {                                                                   \
        g_pWorldController->m_pAudioController->SetSoundBufferFrequencyScale(                                       \
            pLoop->m_pSoundBuffer, g_pDataHandler->m_pWaterController->GetUnderwaterFrequency());                   \
    } else if (!m_pController->m_bUnderwaterPitchbendState && m_bWasUnderwater && g_pWorldController &&             \
               g_pWorldController->m_pAudioController) {                                                            \
        g_pWorldController->m_pAudioController->SetSoundBufferFrequencyScale(pLoop->m_pSoundBuffer, 1.0f);          \
    }

#define UPDATE_LOOP(pLoop, fLoopStrength)                                       \
    if (pLoop && pLoop->IsPlaying()) {                                          \
        pLoop->SetVolumeRaw(FloatToInt(GetEffectsVolume() * fLoopStrength));    \
        CHANGE_PITCH_AT_SURFACE(pLoop)                                          \
    }

void Weather::UpdateSoundVolume() {   // 0x00446170
    GET_STRENGTH
    UPDATE_LOOP(m_pSound, fStrength)
    m_bWasUnderwater = m_pController->m_bUnderwaterPitchbendState;
}

static inline int GetIndex(Weather* pWeather) { return pWeather ? pWeather->m_iIndex : -1; }

// Rain and thunderstorm.
#define HAS_RAIN(pWeather) (GetIndex(pWeather) == 4 || GetIndex(pWeather) == 5)

// Whether the rain neither starts nor stops now.
static inline bool IsRainSteady(WeatherController* pController) {
    if (pController->m_fTransitionScalar > 0.0f && pController->m_fTransitionScalar < 1.0f &&
        !(HAS_RAIN(pController->m_pCurrentWeather) && HAS_RAIN(pController->m_pNextWeather))) {
        return false;
    }
    return true;
}

// Declares fRainStrength: the rain starts only at its threshold.
#define GET_RAIN_STRENGTH                                                                                   \
    float fRainStrength;                                                                                    \
    if (IsRainSteady(m_pController)) fRainStrength = fStrength;                                             \
    else fRainStrength = (fStrength - m_fPrecipitationThreshold) / (1.0f - m_fPrecipitationThreshold);      \
    CLAMP_0_TO_1(fRainStrength)

void WeatherRain::UpdateSoundVolume() {   // 0x0044a840
    GET_STRENGTH
    GET_RAIN_STRENGTH
    UPDATE_LOOP(m_pSound, fStrength)
    UPDATE_LOOP(m_pRainSound, fRainStrength)
    m_bWasUnderwater = m_pController->m_bUnderwaterPitchbendState;
}

void WeatherThunderstorm::UpdateSoundVolume() {   // 0x0044c360
    GET_STRENGTH
    GET_RAIN_STRENGTH
    UPDATE_LOOP(m_pSound, fStrength)
    UPDATE_LOOP(m_pRainSound, fRainStrength)
    for (int i = 0; i < m_iThunderSounds; i++) {
        if (m_apThunderSounds[i] && m_apThunderSounds[i]->IsPlaying()) {
            m_apThunderSounds[i]->SetVolumeRaw(GetEffectsVolume());
            CHANGE_PITCH_AT_SURFACE(m_apThunderSounds[i])
        }
    }
    m_bWasUnderwater = m_pController->m_bUnderwaterPitchbendState;
}

void WeatherThunderstorm::StopAmbientSound() {   // 0x0044c2c0
    m_bSoundPlaying = false;
    m_bRainSoundPlaying = false;
    if (m_pSound) {
        m_pSound->Stop();
        m_pSound->Release(0);
    }
    if (m_pRainSound) {
        m_pRainSound->Stop();
        m_pRainSound->Release(0);
    }
    for (int i = 0; i < 4; i++) {
        if (m_apThunderSounds[i]) {
            m_apThunderSounds[i]->Stop();
            m_apThunderSounds[i]->Release(0);
        }
    }
}
