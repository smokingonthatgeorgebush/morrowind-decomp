// DataHandler: the random environmental sounds of the current region.
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/region.h>
#include <game/sound.h>
#include <game/string_buffer.h>
#include <game/util.h>
#include <game/world_controller.h>

// The [Weather] settings, read once, and the timer between the sounds.
extern bool g_bEnvironmentalSoundTimesRead;       // 0x007c9c9a
extern float g_fMinTimeBetweenEnvironmentalSounds;   // 0x0078a0b8
extern float g_fMaxTimeBetweenEnvironmentalSounds;   // 0x0078a0bc
extern float g_fEnvironmentalSoundTimer;          // 0x0078a0c0
extern float g_fNextEnvironmentalSoundTime;       // 0x0078a0c4

void DataHandler::UpdateEnvironmentalSounds() {
    Cell* pCell = m_pCurrentCell;
    if (!g_bEnvironmentalSoundTimesRead) {
        g_bEnvironmentalSoundTimesRead = true;
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        GetPrivateProfileStringA("Weather", "Minimum Time Between Environmental Sounds", "1.0", pcBuffer, 0x200, ".\\Morrowind.ini");
        g_fMinTimeBetweenEnvironmentalSounds = atof(pcBuffer);
        GetPrivateProfileStringA("Weather", "Maximum Time Between Environmental Sounds", "10.0", pcBuffer, 0x200, ".\\Morrowind.ini");
        g_fMaxTimeBetweenEnvironmentalSounds = atof(pcBuffer);
        if (g_fMaxTimeBetweenEnvironmentalSounds < g_fMinTimeBetweenEnvironmentalSounds + 1.0f)
            g_fMaxTimeBetweenEnvironmentalSounds = g_fMinTimeBetweenEnvironmentalSounds + 1.0f;
        g_fNextEnvironmentalSoundTime = fmod((float)TES3_Rand(0), g_fMaxTimeBetweenEnvironmentalSounds - g_fMinTimeBetweenEnvironmentalSounds) + g_fMinTimeBetweenEnvironmentalSounds;
    }
    if (pCell && (!pCell->IsInterior() || pCell->BehavesAsExterior()) && pCell->GetRegion()) {
        if (m_pSoundRegionalRandomSfx) {
            g_fEnvironmentalSoundTimer = 0.0f;
            if (m_pSoundRegionalRandomSfx->IsPlaying()) return;
            m_pSoundRegionalRandomSfx = 0;
            return;
        }
        g_fEnvironmentalSoundTimer = g_pWorldController->GetDeltaTime() + g_fEnvironmentalSoundTimer;
        if (g_fEnvironmentalSoundTimer <= g_fNextEnvironmentalSoundTime) return;
        g_fEnvironmentalSoundTimer = 0.0f;
        g_fNextEnvironmentalSoundTime = fmod((float)TES3_Rand(0), g_fMaxTimeBetweenEnvironmentalSounds - g_fMinTimeBetweenEnvironmentalSounds) + g_fMinTimeBetweenEnvironmentalSounds;
        Sound* pSound = pCell->GetRegion()->GetRandomSound();
        m_pSoundRegionalRandomSfx = pSound;
        if (!pSound) return;
        AudioController* pAudio = g_pWorldController->m_pAudioController;
        AddSound(pSound, 0, 0, pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250, 1.0f, false, 0);
        return;
    }
    if (m_pSoundRegionalRandomSfx) {
        m_pSoundRegionalRandomSfx->Stop();
        RemoveSound(m_pSoundRegionalRandomSfx, 0);
    }
}
