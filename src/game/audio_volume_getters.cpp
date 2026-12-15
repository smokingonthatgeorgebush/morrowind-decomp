// AudioController: the effect volume settings, raw or scaled by the master.
#include <game/audio_controller.h>

int AudioController::GetEffectsVolume(unsigned char ucRaw) {
    return ucRaw == 1 ? m_ucVolumeEffects : m_ucVolumeEffects * m_ucVolumeMaster / 250;
}

int AudioController::GetVoiceVolume(unsigned char ucRaw) {
    return ucRaw == 1 ? m_ucVolumeVoice : m_ucVolumeVoice * m_ucVolumeMaster / 250;
}

int AudioController::GetFootstepsVolume(unsigned char ucRaw) {
    return ucRaw == 1 ? m_ucVolumeFootsteps : m_ucVolumeFootsteps * m_ucVolumeMaster / 250;
}
