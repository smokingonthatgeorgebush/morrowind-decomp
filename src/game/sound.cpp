// TES3::Sound: construction and control of the sound's buffer through the
// AudioController.
#include <windows.h>
#include <game/audio_controller.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/sound.h>
#include <game/tes3_file.h>
#include <game/world_controller.h>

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

bool Sound::Play(int iPlaybackFlags, unsigned char ucVolume, float fPitch, bool bIsNot3D) {
    if (!m_pSoundBuffer) {
        LoadBuffer(!bIsNot3D);
    } else if (bIsNot3D && (m_pSoundBuffer->m_dwFlags & DSBCAPS_CTRL3D)) {
        g_pWorldController->m_pAudioController->SetSoundBufferPosition(m_pSoundBuffer, g_pWorldController->GetMobilePlayer()->m_pReference->m_kPosition);
        g_pWorldController->m_pAudioController->SetSoundBufferVelocity(m_pSoundBuffer, NiPoint3::ZERO);
    }
    if (m_pSoundBuffer) {
        if (ucVolume == 0xFD) ucVolume = g_pWorldController->m_pAudioController->m_ucVolumeMaster;
        if (m_ucMaxDistance == 0xFF && m_ucMinDistance == 0xFF) m_pSoundBuffer->m_lVolumeOffset = 0;
        unsigned char ucScaled = (unsigned char)((m_ucVolume * (1.0f / 255.0f)) * ucVolume);
        g_pWorldController->m_pAudioController->SetSoundBufferCurrentPosition(m_pSoundBuffer, 0.01f);
        g_pWorldController->m_pAudioController->SetSoundBufferVolume(m_pSoundBuffer, ucScaled);
        g_pWorldController->m_pAudioController->SetSoundBufferFrequencyScale(m_pSoundBuffer, fPitch);
        g_pWorldController->m_pAudioController->CommitDeferredSettings();
        g_pWorldController->m_pAudioController->PlaySoundBuffer(m_pSoundBuffer, iPlaybackFlags);
        return true;
    }
    return false;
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
// NAME and FNAM with their terminators, then volume and the two distances.
bool Sound::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    pFile->WriteChunkData('MANF', m_szFilename, lstrlenA(m_szFilename) + 1);
    pFile->WriteChunkData('ATAD', &m_ucVolume, 3);
    pFile->EndRecord();
    return true;
}

void Sound::SetUnknown10(bool bSet) {
    m_cUnknown10 = bSet;
    if (bSet) g_pWorldController->m_pAudioController->Unknown402eb0((int)m_pSoundBuffer);
    else g_pWorldController->m_pAudioController->Unknown402eb0((int)m_pSoundBuffer);
}

void Sound::SetVolumeRaw(unsigned char ucVolume) {
    if (g_pWorldController && g_pWorldController->m_pAudioController && m_pSoundBuffer && m_pSoundBuffer->m_pBuffer) {
        float fVolume = (float)m_ucVolume * ucVolume * 0.004f;
        g_pWorldController->m_pAudioController->SetSoundBufferVolume(m_pSoundBuffer, FloatToInt(fVolume));
    }
}
