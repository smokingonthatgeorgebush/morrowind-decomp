// What the weathers' Update functions share. Working names.
#ifndef GAME_WEATHER_UPDATE_H
#define GAME_WEATHER_UPDATE_H

#include <game/audio_controller.h>
#include <game/data_handler.h>
#include <game/ni_matrix.h>
#include <game/sound.h>
#include <game/util.h>
#include <game/water_controller.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

// The part of an NiAVObject that the weathers turn.
struct WeatherNodeTransform {
    char m_pad00[0x2C];
    NiMatrix3 m_kLocalRotation;   // +0x2C
};

#define CURRENT_WIND (*(NiPoint3*)m_pController->m_afWindVelocityCurrWeather)
#define NEXT_WIND (*(NiPoint3*)m_pController->m_afWindVelocityNextWeather)

static inline int GetCurrentIndex(WeatherController* pController) {
    return pController->m_pCurrentWeather ? pController->m_pCurrentWeather->m_iIndex : -1;
}

static inline int GetNextIndex(WeatherController* pController) {
    return pController->m_pNextWeather ? pController->m_pNextWeather->m_iIndex : -1;
}

static inline unsigned char GetEffectsVolume() {
    return g_pWorldController->m_pAudioController->m_ucVolumeMaster *
           g_pWorldController->m_pAudioController->m_ucVolumeEffects / 250;
}

// Sounds play slower under water.
static inline void SlowSoundUnderwater(Weather* pWeather) {
    if (pWeather->m_pController->m_bUnderwaterPitchbendState && g_pWorldController && g_pWorldController->m_pAudioController) {
        g_pWorldController->m_pAudioController->SetSoundBufferFrequencyScale(
            pWeather->m_pSound->m_pSoundBuffer, g_pDataHandler->m_pWaterController->GetUnderwaterFrequency());
    }
}

// Declares fWind: the wind's present speed (or the setting when there is none)
// with a random change, as long as that stays between half the setting and
// twice it. GetWindLength gives 0 for no wind. As a function it compiles to
// different code.
#define PICK_WIND_SPEED(iWeather, GetWindLength)                                          \
    float fSpeed = m_fWindSpeed * 8.0f;                                                   \
    if (fSpeed > 70.0f) fSpeed = 70.0f;                                                   \
    float fWind = 0.0f;                                                                   \
    if (GetCurrentIndex(m_pController) == iWeather) {                                     \
        fWind = GetWindLength(CURRENT_WIND);                                              \
    } else if (m_pController->m_pNextWeather) {                                           \
        fWind = GetWindLength(NEXT_WIND);                                                 \
    }                                                                                     \
    if (fWind == 0.0f) fWind = fSpeed;                                                    \
    float fGust = ((TES3_Rand(0) % 0x7FFF) * (1.0f / 32767.0f) - 0.5f) * fSpeed + fWind;  \
    if (fGust > fSpeed * 0.5f && fGust < fSpeed * 2.0f) fWind = fGust;

// Straightens the clouds of the weather that is on, and sends the wind along Y.
#define BLOW_ALONG_Y(iWeather)                                                                         \
    if (m_pController->m_pCurrentWeather->m_iIndex == iWeather) {                                      \
        WeatherNodeTransform* pClouds = (WeatherNodeTransform*)m_pController->m_apTriShapes[1];        \
        NiMatrix3 kRotation;                                                                           \
        kRotation.MakeRotation(0.0f, 0.0f, 0.0f, 1.0f);                                                \
        pClouds->m_kLocalRotation.Assign(kRotation);                                                   \
        CURRENT_WIND = NiPoint3(0.0f, fWind, 0.0f);                                                    \
    } else {                                                                                           \
        WeatherNodeTransform* pClouds = (WeatherNodeTransform*)m_pController->m_apTriShapes[2];        \
        NiMatrix3 kRotation;                                                                           \
        kRotation.MakeRotation(0.0f, 0.0f, 0.0f, 1.0f);                                                \
        pClouds->m_kLocalRotation.Assign(kRotation);                                                   \
        NEXT_WIND = NiPoint3(0.0f, fWind, 0.0f);                                                       \
    }

// Finds the ambient loop the first time, then plays it while there is more
// than a twentieth of the weather. WeatherClear does without the slowing.
static inline void UpdateAmbientSound(Weather* pWeather, float fStrength, bool bSlowUnderwater) {
    if (pWeather->m_pSound) pWeather->m_pSound->LoadBuffer(false);
    if (!pWeather->m_pSound) {
        pWeather->m_pSound = pWeather->m_pController->m_pDataHandler->GetNonDynamicData()->FindSound(pWeather->m_acAmbientSoundID);
        if (pWeather->m_pSound) {
            pWeather->m_pSound->LoadBuffer(false);
            pWeather->m_pSound->SetVolumeRaw(FloatToInt(GetEffectsVolume() * fStrength));
            if (bSlowUnderwater) SlowSoundUnderwater(pWeather);
        }
    }
    if (fStrength < 0.05f) {
        pWeather->m_bSoundPlaying = false;
        if (pWeather->m_pSound && pWeather->m_pSound->IsPlaying()) pWeather->m_pSound->Stop();
    } else if (pWeather->m_pSound && !pWeather->m_pSound->IsPlaying()) {
        pWeather->m_bSoundPlaying = true;
        pWeather->m_pSound->Play(1, (unsigned char)(GetEffectsVolume() * fStrength), 1.0f, true);
        if (bSlowUnderwater) SlowSoundUnderwater(pWeather);
    }
}

#endif // GAME_WEATHER_UPDATE_H
