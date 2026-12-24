// The Update functions of rain, snow and the thunderstorm.
#include <math.h>
#include <game/weather_particle.h>
#include <game/weather_update.h>
#include <ni/NiMaterialProperty.h>
#include <ni/NiNode.h>

// Set while the snow should be there at once instead of coming in with time.
extern bool g_bFillSnow;   // 0x00785fac: working name

static inline float GetWindLength(const NiPoint3& kWind) {
    if (kWind.x == NiPoint3::ZERO.x && kWind.y == NiPoint3::ZERO.y && kWind.z == NiPoint3::ZERO.z) return 0.0f;
    return kWind.Length();
}

// Declares uiWanted: how many particles belong to the weather's strength.
#define GET_WANTED_PARTICLES                                                                              \
    unsigned int uiWanted = (unsigned int)floor(                                                          \
        (fStrength - m_fPrecipitationThreshold) * m_fMaxParticles / (1.0f - m_fPrecipitationThreshold));  \
    uiWanted = uiWanted > 0 ? uiWanted : 0;

// Declares fRoll, from 0 to 1.
#define ROLL                          \
    double fRoll = TES3_Rand(0);      \
    fRoll /= 32767.0;

// Declares fMissing: the share of the wanted particles that is not there.
#define GET_MISSING_SHARE(iActive) double fMissing = (double)(uiWanted - iActive) / (double)uiWanted;

// The wind turns what falls about the X axis.
#define TILT_PRECIPITATION(fSign)                                                                 \
    m_kPrecipitationTiltAxis.x = 1.0f;                                                            \
    m_kPrecipitationTiltAxis.y = 0.0f;                                                            \
    m_kPrecipitationTiltAxis.z = 0.0f;                                                            \
    m_fPrecipitationTilt = (float)atan((float)sqrt(fWind * fWind) * 0.02f) fSign;

// Takes a particle that is not in use and starts it; 0 when there is none left.
static inline WeatherParticle* StartParticle(WeatherController* pController, int iType, float fRadius, float fHeightMin, float fHeightMax) {
    IteratedList::Node* pNode = pController->m_kInactiveParticles.GetFirst();
    while (pNode) {
        WeatherParticle* pParticle = (WeatherParticle*)pNode->m_pData;
        if (pParticle->GetType() == iType) {
            pController->m_kInactiveParticles.RemoveNode(pNode);
            pParticle->Start(pController, fRadius, fHeightMin, fHeightMax);
            return pParticle;
        }
        pNode = pController->m_kInactiveParticles.GetNext();
    }
    return 0;
}

// Starts up to fNew particles, until uiWanted are in the air.
#define ADD_PARTICLES(iType, iActive)                                                                                   \
    for (i = 0; i < fNew; i++) {                                                                                        \
        WeatherParticle* pParticle = StartParticle(m_pController, iType, m_fPrecipitationRadius,                        \
                                                   m_fPrecipitationHeightMin, m_fPrecipitationHeightMax);               \
        if (!pParticle) break;                                                                                          \
        m_pController->m_kActiveParticles.AddTail(pParticle);                                                           \
        pParticle->m_spNode->SetAppCulled(false);                                                                       \
        iActive++;                                                                                                      \
        if (m_pController->m_kActiveParticles.m_uiCount >= uiWanted) break;                                             \
    }

void WeatherSnow::Update(float fStrength, float fDeltaTime) {   // 0x004502a0
    int i;
    GET_WANTED_PARTICLES
    ROLL
    GET_MISSING_SHARE(m_pController->m_iActiveSnowParticles)
    PICK_WIND_SPEED(8, GetWindLength)
    BLOW_ALONG_Y(8)
    TILT_PRECIPITATION()
    if (m_pController->m_bUnderwaterPitchbendState || fStrength < m_fPrecipitationThreshold) m_pController->m_spSnowRoot->SetAppCulled(true);
    else m_pController->m_spSnowRoot->SetAppCulled(false);
    if (!(fStrength < m_fPrecipitationThreshold)) {
        if (fRoll <= fMissing) {
            double fNew = (double)(uiWanted - m_pController->m_iActiveSnowParticles);
            if (!g_bFillSnow) fNew = fDeltaTime / m_fPrecipitationEntranceSpeed * fNew;
            ADD_PARTICLES(WEATHER_PARTICLE_SNOW, m_pController->m_iActiveSnowParticles)
        }
        NiMaterialProperty* pMaterial =
            (NiMaterialProperty*)(NiProperty*)m_pController->m_spSnowRoot->GetProperty(NiProperty::MATERIAL);
        if (pMaterial) {
            pMaterial->m_fAlpha = (fStrength - m_fPrecipitationThreshold) / (1.0f - m_fPrecipitationThreshold);
            pMaterial->m_usFlags |= 1;
        }
    } else {
        m_pController->m_spSnowRoot->SetAppCulled(true);
    }
    if (!m_pSound) LoadAmbientSound(this, fStrength, true);
    else m_pSound->LoadBuffer(false);
    PlayAmbientSound(this, fStrength, true);
    g_bFillSnow = false;
}

// Declares fRain: how hard it rains, from 0 to 1. Between two weathers with
// rain that is all of the strength; otherwise it begins at the threshold.
#define GET_RAIN                                                                                                    \
    float fRain;                                                                                                    \
    if (IsRainSteady(m_pController)) fRain = fStrength;                                                             \
    else fRain = (fStrength - m_fPrecipitationThreshold) / (1.0f - m_fPrecipitationThreshold);                      \
    if (!(fRain > 0.0f)) fRain = 0.0f;                                                                              \
    if (!IsRainSteady(m_pController) && fStrength < m_fPrecipitationThreshold) fRain = 0.0f;

#define SHOW_RAIN                                                                                       \
    if (fStrength < m_fPrecipitationThreshold) m_pController->m_spRainRoot->SetAppCulled(true);         \
    else m_pController->m_spRainRoot->SetAppCulled(false);

#define LOAD_RAIN_SOUND                                                                                             \
    if (!m_pRainSound) {                                                                                            \
        m_pRainSound = m_pController->m_pDataHandler->GetNonDynamicData()->FindSound(m_acRainSoundID);              \
        if (m_pRainSound) {                                                                                         \
            m_pRainSound->LoadBuffer(false);                                                                        \
            m_pRainSound->SetVolumeRaw(FloatToInt(GetEffectsVolume() * fRain));                                     \
            SlowSoundUnderwater(m_pController, m_pRainSound);                                                       \
        }                                                                                                           \
    }

#define ADD_RAIN                                                                                                    \
    if (fRoll <= fMissing && (IsRainSteady(m_pController) || !(fStrength < m_fPrecipitationThreshold))) {           \
        double fNew = (double)(uiWanted - m_pController->m_iActiveRainParticles) * fDeltaTime /                     \
                      m_fPrecipitationEntranceSpeed;                                                                \
        ADD_PARTICLES(WEATHER_PARTICLE_RAIN, m_pController->m_iActiveRainParticles)                                 \
    }

#define PLAY_RAIN_SOUND                                                                                             \
    if (fRain == 0.0f && m_pRainSound && m_pRainSound->IsPlaying()) m_pRainSound->Stop();                           \
    if (fRain > 0.0f && m_pRainSound && !m_pRainSound->IsPlaying()) {                                               \
        m_bRainSoundPlaying = true;                                                                                 \
        m_pRainSound->Play(1, (unsigned char)(GetEffectsVolume() * fRain), 1.0f, true);                             \
        SlowSoundUnderwater(m_pController, m_pRainSound);                                                           \
    }

void WeatherRain::Update(float fStrength, float fDeltaTime) {   // 0x0044ab50
    int i;
    PICK_WIND_SPEED_IN_RAIN(4, GetWindLength)
    GET_WANTED_PARTICLES
    if (IsRainSteady(m_pController)) uiWanted = (unsigned int)m_fMaxParticles;
    ROLL
    GET_MISSING_SHARE(m_pController->m_iActiveRainParticles)
    GET_RAIN
    SHOW_RAIN
    if (m_pRainSound) m_pRainSound->LoadBuffer(false);
    if (m_pSound) m_pSound->LoadBuffer(false);
    TILT_PRECIPITATION(* -1.0f)
    LOAD_RAIN_SOUND
    ADD_RAIN
    PLAY_RAIN_SOUND
    BLOW_ALONG_Y_IF(4, GetCurrentIndex(m_pController))
    if (!m_pSound) LoadAmbientSound(this, fStrength, true);
    PlayAmbientSound(this, fStrength, true);
}

// The water shows the lightning.
static inline void RefreshWater() {
    if (g_pDataHandler && g_pDataHandler->m_pWaterController) g_pDataHandler->m_pWaterController->MarkDirty();
}

void WeatherThunderstorm::Update(float fStrength, float fDeltaTime) {   // 0x0044c760
    int i;
    PICK_WIND_SPEED_IN_RAIN(5, GetWindLength)
    GET_WANTED_PARTICLES
    if (IsRainSteady(m_pController)) uiWanted = (unsigned int)m_fMaxParticles;
    ROLL
    double fThunder = fStrength * m_fThunderFrequency * fDeltaTime;
    GET_MISSING_SHARE(m_pController->m_iActiveRainParticles)
    GET_RAIN
    if (m_pRainSound) m_pRainSound->LoadBuffer(false);
    if (m_pSound) m_pSound->LoadBuffer(false);
    for (i = 0; i < 4; i++) {
        if (m_apThunderSounds[i]) m_apThunderSounds[i]->LoadBuffer(false);
    }
    TILT_PRECIPITATION(* -1.0f)
    SHOW_RAIN
    for (i = 0; i < 4; i++) {
        if (!m_apThunderSounds[i]) {
            m_apThunderSounds[i] = m_pController->m_pDataHandler->GetNonDynamicData()->FindSound(m_aacThunderSoundIDs[i]);
            if (m_apThunderSounds[i]) {
                m_apThunderSounds[i]->LoadBuffer(false);
                m_iThunderSounds++;
            }
        } else {
            m_apThunderSounds[i]->LoadBuffer(false);
        }
    }
    LOAD_RAIN_SOUND
    if (fThunder * 0.2 >= fRoll && fStrength >= m_fThunderThreshold) {
        // Lightning strikes; the first sounds go with the brightest flashes.
        if (m_iThunderSounds > 0) {
            i = TES3_Rand(0) % m_iThunderSounds;
            if (m_apThunderSounds[i]) {
                m_apThunderSounds[i]->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeEffects *
                                                  g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250, 1.0f, true);
                SlowSoundUnderwater(m_pController, m_apThunderSounds[i]);
            }
        }
        if (m_iThunderSounds) {
            float fSounds = m_iThunderSounds;
            m_pController->m_fActiveThunderFlashIntensity += (m_iThunderSounds - i) / fSounds;
        } else {
            m_pController->m_fActiveThunderFlashIntensity = 1.0f;
        }
        RefreshWater();
    } else if (m_pController->m_fActiveThunderFlashIntensity > 0.0f) {
        m_pController->m_fActiveThunderFlashIntensity -= fDeltaTime * m_fFlashDecrement;
        if (m_pController->m_fActiveThunderFlashIntensity <= 0.0f) {
            m_pController->m_fActiveThunderFlashIntensity = 0.0f;
            RefreshWater();
        }
    }
    ADD_RAIN
    PLAY_RAIN_SOUND
    if (!m_pSound) LoadAmbientSound(this, fStrength, true);
    PlayAmbientSound(this, fStrength, true);
    BLOW_ALONG_Y(5)
}
