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

static inline unsigned char GetEffectsVolume() {
    return g_pWorldController->m_pAudioController->m_ucVolumeMaster *
           g_pWorldController->m_pAudioController->m_ucVolumeEffects / 250;
}

// Sounds play slower under water.
static inline void SlowSoundUnderwater(WeatherController* pController, Sound*& pSound) {
    if (pController->m_bUnderwaterPitchbendState && g_pWorldController && g_pWorldController->m_pAudioController) {
        g_pWorldController->m_pAudioController->SetSoundBufferFrequencyScale(
            pSound->m_pSoundBuffer, g_pDataHandler->m_pWaterController->GetUnderwaterFrequency());
    }
}

// Declares fWind: the wind's present speed (or the setting when there is none)
// with a random change, as long as that stays between half the setting and
// twice it. GetWindLength gives 0 for no wind. As a function it compiles to
// different code.
#define PICK_WIND_SPEED_WITH(iWeather, GetWindLength, RANDOM_CHANGE)          \
    float fSpeed = m_fWindSpeed * 8.0f;                                       \
    if (fSpeed > 70.0f) fSpeed = 70.0f;                                       \
    float fWind = 0.0f;                                                       \
    if (GetCurrentIndex(m_pController) == iWeather) {                         \
        fWind = GetWindLength(CURRENT_WIND);                                  \
    } else if (m_pController->m_pNextWeather) {                               \
        fWind = GetWindLength(NEXT_WIND);                                     \
    }                                                                         \
    if (fWind == 0.0f) fWind = fSpeed;                                        \
    float fGust = RANDOM_CHANGE * fSpeed + fWind;                             \
    if (fGust > fSpeed * 0.5f && fGust < fSpeed * 2.0f) fWind = fGust;

// Up to half the weather's wind speed either way, or a quarter when it rains.
#define RANDOM_HALF ((TES3_Rand(0) % 0x7FFF) * (1.0f / 32767.0f) - 0.5f)
#define PICK_WIND_SPEED(iWeather, GetWindLength) PICK_WIND_SPEED_WITH(iWeather, GetWindLength, RANDOM_HALF)
#define PICK_WIND_SPEED_IN_RAIN(iWeather, GetWindLength) \
    PICK_WIND_SPEED_WITH(iWeather, GetWindLength, (RANDOM_HALF * 0.5f))

// Straightens the clouds of the weather that is on, and sends the wind along Y.
#define BLOW_ALONG_Y_IF(iWeather, iCurrentWeather)                                                 \
    if (iCurrentWeather == iWeather) {                                                             \
        WeatherNodeTransform* pClouds = (WeatherNodeTransform*)m_pController->m_apTriShapes[1];    \
        NiMatrix3 kRotation;                                                                       \
        kRotation.MakeRotation(0.0f, 0.0f, 0.0f, 1.0f);                                            \
        pClouds->m_kLocalRotation.Assign(kRotation);                                               \
        CURRENT_WIND = NiPoint3(0.0f, fWind, 0.0f);                                                \
    } else {                                                                                       \
        WeatherNodeTransform* pClouds = (WeatherNodeTransform*)m_pController->m_apTriShapes[2];    \
        NiMatrix3 kRotation;                                                                       \
        kRotation.MakeRotation(0.0f, 0.0f, 0.0f, 1.0f);                                            \
        pClouds->m_kLocalRotation.Assign(kRotation);                                               \
        NEXT_WIND = NiPoint3(0.0f, fWind, 0.0f);                                                   \
    }
#define BLOW_ALONG_Y(iWeather) BLOW_ALONG_Y_IF(iWeather, m_pController->m_pCurrentWeather->m_iIndex)

// Finds the ambient loop.
static inline void LoadAmbientSound(Weather* pWeather, float fStrength, bool bSlowUnderwater) {
    pWeather->m_pSound = pWeather->m_pController->m_pDataHandler->GetNonDynamicData()->FindSound(pWeather->m_acAmbientSoundID);
    if (pWeather->m_pSound) {
        pWeather->m_pSound->LoadBuffer(false);
        pWeather->m_pSound->SetVolumeRaw(FloatToInt(GetEffectsVolume() * fStrength));
        if (bSlowUnderwater) SlowSoundUnderwater(pWeather->m_pController, pWeather->m_pSound);
    }
}

// Plays the ambient loop while there is more than a twentieth of the weather.
static inline void PlayAmbientSound(Weather* pWeather, float fStrength, bool bSlowUnderwater) {
    if (fStrength < 0.05f) {
        pWeather->m_bSoundPlaying = false;
        if (pWeather->m_pSound && pWeather->m_pSound->IsPlaying()) pWeather->m_pSound->Stop();
    } else if (pWeather->m_pSound && !pWeather->m_pSound->IsPlaying()) {
        pWeather->m_bSoundPlaying = true;
        pWeather->m_pSound->Play(1, (unsigned char)(GetEffectsVolume() * fStrength), 1.0f, true);
        if (bSlowUnderwater) SlowSoundUnderwater(pWeather->m_pController, pWeather->m_pSound);
    }
}

// WeatherClear does without the slowing.
static inline void UpdateAmbientSound(Weather* pWeather, float fStrength, bool bSlowUnderwater) {
    if (pWeather->m_pSound) pWeather->m_pSound->LoadBuffer(false);
    if (!pWeather->m_pSound) LoadAmbientSound(pWeather, fStrength, bSlowUnderwater);
    PlayAmbientSound(pWeather, fStrength, bSlowUnderwater);
}

#endif // GAME_WEATHER_UPDATE_H
