// TES3::Sound: construction and control of the sound's buffer through the
// AudioController.
#include <game/audio_controller.h>
#include <game/sound.h>

Sound::Sound() {
    memset(m_szID, 0, sizeof(m_szID));
    memset(m_szFilename, 0, sizeof(m_szFilename));
    memset(&m_ucVolume, 0, 3);   // volume and the min/max distances
    m_ucVolume = 0xFF;
    m_cUnknown10 = 1;
    m_kObjectType.m_iType = 0x4E554F53;   // SOUN
    m_pSoundBuffer = 0;
}

Sound::~Sound() {
    Release(0);
}

void Sound::Release(int) {
    if (m_pSoundBuffer) {
        if (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_PLAYING) {
            g_pWorldController->m_pAudioController->StopSoundBuffer(m_pSoundBuffer);
        }
        g_pWorldController->m_pAudioController->ReleaseSoundBuffer(m_pSoundBuffer);
        m_pSoundBuffer = 0;
    }
}

bool Sound::IsPlaying() {
    if (m_pSoundBuffer) {
        if (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_PLAYING) return true;
    }
    return false;
}

bool Sound::IsLooping() {
    if (m_pSoundBuffer) {
        if (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_LOOPING) return true;
    }
    return false;
}

void Sound::Stop() {
    if (m_pSoundBuffer && (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_PLAYING)) {
        g_pWorldController->m_pAudioController->StopSoundBuffer(m_pSoundBuffer);
    }
}

// The record's volume scaled by ucVolume (0-250).
void Sound::SetVolumeRaw(unsigned char ucVolume) {
    if (g_pWorldController && g_pWorldController->m_pAudioController && m_pSoundBuffer && m_pSoundBuffer->m_pBuffer) {
        float fVolume = (float)m_ucVolume * ucVolume * 0.004f;
        g_pWorldController->m_pAudioController->SetSoundBufferVolume(m_pSoundBuffer, FloatToInt(fVolume));
    }
}
