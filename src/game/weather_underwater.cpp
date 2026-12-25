// WeatherController::UpdateUnderwater: the sound under water.
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/node_transform.h>
#include <game/sound.h>
#include <game/water_controller.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>

static inline unsigned char GetEffectsVolume() {
    return g_pWorldController->m_pAudioController->m_ucVolumeMaster *
           g_pWorldController->m_pAudioController->m_ucVolumeEffects / 250;
}

static inline void MarkWaterDirty() {
    if (g_pDataHandler && g_pDataHandler->m_pWaterController) g_pDataHandler->m_pWaterController->MarkDirty();
}

// The caller passes the cell's water level; the original replaces it with the
// height of the water plane at once.
void WeatherController::UpdateUnderwater(float fCameraHeight, float fWaterLevel) {   // 0x00440af0
    fWaterLevel = NODE_TRANSFORM(g_pDataHandler->m_pWaterController->m_spWaterNode)->m_kWorldPosition.z;
    if (!m_pSoundUnderwater) {
        m_pSoundUnderwater = g_pDataHandler->m_pNonDynamicData->FindSound("Underwater");
        if (m_pSoundUnderwater) m_pSoundUnderwater->LoadBuffer(false);
    }
    if (!(g_pDataHandler->GetCurrentCell()->m_uiCellFlags & 2)) {   // no water here
        if (m_bUnderwaterPitchbendState == true) {
            m_bUnderwaterPitchbendState = false;
            MarkWaterDirty();
        }
        if (m_pSoundUnderwater && m_pSoundUnderwater->IsPlaying()) m_pSoundUnderwater->Stop();
    } else if (fCameraHeight < fWaterLevel) {
        if (!m_bUnderwaterPitchbendState) {
            m_bUnderwaterPitchbendState = true;
            MarkWaterDirty();
            if (m_pSoundUnderwater) m_pSoundUnderwater->Play(1, GetEffectsVolume(), 1.0f, true);
        }
    } else if (m_bUnderwaterPitchbendState == true) {
        m_bUnderwaterPitchbendState = false;
        MarkWaterDirty();
        if (m_pSoundUnderwater && m_pSoundUnderwater->IsPlaying()) m_pSoundUnderwater->Stop();
    }
    g_pDataHandler->SetSoundsUnderwater(m_bUnderwaterPitchbendState);
}
