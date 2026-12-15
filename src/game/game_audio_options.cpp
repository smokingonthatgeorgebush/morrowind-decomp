// Applying the saved audio options to the audio controller.
#include <game/game.h>
#include <game/audio_controller.h>

void Game::ApplyAudioOptions(AudioController* pAudio) {
    if (pAudio) {
        pAudio->m_ucVolumeMaster = m_ucVolumeMaster;
        pAudio->m_ucVolumeVoice = m_ucVolumeVoice;
        pAudio->m_ucVolumeEffects = m_ucVolumeEffects;
        pAudio->m_ucVolumeFootsteps = m_ucVolumeFootsteps;
        pAudio->SetMusicVolume(m_fMusicVolume);
        pAudio->SetUnknown18(m_ucUnknown58);
    }
}
