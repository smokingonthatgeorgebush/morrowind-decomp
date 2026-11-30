// TES3 AudioController: DirectSound device, listener, sound buffers and music.
// Code 0x00401ce0-0x00403c80, static initialisers 0x00403c90-0x00404308.
#include <windows.h>
#include <dsound.h>
#include <strmif.h>
#include <control.h>
#include <uuids.h>
#include <io.h>
#include <evcode.h>
#include <math.h>
#include <mw/common.h>
#include <stdlib.h>
#include <string.h>

void FUN_006e9a00(const char* pcFormat, ...);   // log message
void FUN_00476e20(const char* pcFormat, ...);   // report an error
void FUN_00477400(const char* pcFormat, ...);   // report a missing file

// Round with the FPU's current mode instead of the C runtime's truncation.
inline int FloatToInt(float f) {
    int i;
    __asm fld f
    __asm fistp i
    return i;
}

// DirectX 7 values; VC6's own dsound.h predates them.
#ifndef DSBCAPS_LOCDEFER
#define DSBCAPS_LOCDEFER 0x00040000
#endif
#ifndef DSBPLAY_TERMINATEBY_TIME
#define DSBPLAY_TERMINATEBY_TIME 0x00000008
#define DSBPLAY_TERMINATEBY_DISTANCE 0x00000010
#endif

class DataHandler {
public:
    int KillSounds(int iLevel);   // stop sounds to free channels; 1 = least important
};
extern DataHandler* g_pDataHandler;   // 0x007c67e0

class WorldController {
public:
    float FUN_0040f950(int iIndex);   // a float setting by id
    char m_pad00[0x20];
    unsigned int m_uiTimeMs;   // +0x20
};
extern WorldController* g_pWorldController;

static DWORD s_dwSoundBufferPosition;   // last position set by SetSoundBufferCurrentPosition

// NetImmerse's NiMatrix3 (only what this file needs).
class NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& kMat);
    void MakeXRotation(float fAngle);
    NiMatrix3 operator*(const NiMatrix3& kMat) const;
    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { return m_pEntry[uiRow][uiCol]; }
    float m_pEntry[3][3];
};

// Macros, not const floats: a const float computed from another becomes a
// run-time static initialiser in VC6.
#define NI_PI 3.1415926535897932f
#define NI_HALF_PI (0.5f * NI_PI)

// NetImmerse's NiPoint3 (only what this file needs).
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& kPt) {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

// A loaded sound: its DirectSound buffer, optional 3D interface and data.
struct SoundBuffer {
    IDirectSoundBuffer* m_pBuffer;        // +0x00
    IDirectSound3DBuffer* m_p3DBuffer;    // +0x04
    char m_unknown08[0x18];
    DWORD m_dwFlags;                      // +0x20: DSBCAPS_* the buffer was created with
    DWORD m_dwSize;                       // +0x24: buffer size in bytes
    char m_unknown28[4];
    WAVEFORMATEX* m_pFormat;              // +0x2C
    char m_unknown30[0x14];
    void* m_pData;                        // +0x44
    long m_lVolumeOffset;                 // +0x48: subtracted from the volume, in hundredths of dB
    unsigned char m_ucVolume;             // +0x4C: 0-255
    char m_pad4D[3];
    float m_fMinDistance;                 // +0x50: kept when there is no 3D buffer
    float m_fMaxDistance;                 // +0x54
};
MW_ASSERT_SIZE(SoundBuffer, 0x58);

class AudioController {
public:
    void Shutdown();
    bool IsDirectSoundAvailable();
    void ReleaseSoundBuffer(SoundBuffer* pBuffer);
    float GetMusicVolume();
    SoundBuffer* DuplicateSoundBuffer(SoundBuffer* pSource);
    float GetSoundBufferAmplitude(SoundBuffer* pBuffer);
    void PlaySoundBuffer(SoundBuffer* pBuffer, DWORD dwFlags);
    void StopSoundBuffer(SoundBuffer* pBuffer);
    void SetSoundBufferCurrentPosition(SoundBuffer* pBuffer, float fFraction);
    void SetSoundBufferVolume(SoundBuffer* pBuffer, unsigned char ucVolume);
    void SetSoundBufferFrequencyScale(SoundBuffer* pBuffer, float fScale);
    void SetSoundBufferMinMaxDistance(SoundBuffer* pBuffer, float fMin, float fMax);
    void SetSoundBufferVelocity(SoundBuffer* pBuffer, const NiPoint3& kVelocity);
    void SetSoundBufferPosition(SoundBuffer* pBuffer, const NiPoint3& kPosition);
    DWORD GetSoundBufferStatus(SoundBuffer* pBuffer);
    void Unknown402eb0(int unused);
    void SetListenerDistanceFactor(float fFactor);
    void SetListenerDopplerFactor(float fFactor);
    void SetListenerRolloffFactor(float fFactor);
    void SetListenerVelocity(const NiPoint3& kVelocity);
    void SetListenerPosition(const NiPoint3& kPosition);
    void SetListenerOrientation(const NiMatrix3& kRotation);
    void CommitDeferredSettings();
    unsigned char GetUnknown18();
    void SetUnknown18(unsigned char ucValue);
    void PauseMusic();
    void UnpauseMusic();
    void ReleaseMusic();
    void StopMusic();
    void LoadMusic(const char* pcPath);
    void FadeOutMusic(int iDurationMs);
    void PlayMusic();
    void SetMusicVolume(float fVolume);
    void ChangeMusicTrack(const char* pcPath, int iFadeTime, float fVolume);
    void UpdateMusic();
    void StopMusicGraph();

    bool m_bListenerDirty;                // +0x000: deferred 3D settings to commit
    bool m_bUnknown001;                   // +0x001
    char m_pad002[2];
    unsigned int m_uiFlags;               // +0x004: bit 1 = DirectSound unavailable
    unsigned int m_uiMusicFlags;          // +0x008: bit 1 = music playing, bit 2 = paused
    IDirectSound* m_pDirectSound;         // +0x00C
    IDirectSoundBuffer* m_pPrimaryBuffer; // +0x010
    IDirectSound3DListener* m_pListener;  // +0x014
    unsigned char m_ucUnknown018;         // +0x018: 0..5
    char m_pad019[3];
    DSCAPS m_kCaps;                       // +0x01C
    char m_szMusicTrack[MAX_PATH];        // +0x07C: next track (ChangeMusicTrack)
    char m_szCurrentTrack[MAX_PATH];      // +0x180: track loaded by LoadMusic
    unsigned int m_uiMusicFadeStart;      // +0x284: ms
    unsigned int m_uiMusicFadeEnd;        // +0x288
    float m_fNextMusicVolume;             // +0x28C: volume for the track set by ChangeMusicTrack
    unsigned char m_ucUnknown290;         // +0x290
    char m_pad291[3];
    float m_fMusicVolume;                 // +0x294: 0-1
    char m_pad298[4];
    long m_lMusicVolumeBefore;            // +0x29C: restored when the music stops
    IGraphBuilder* m_pMusicGraph;         // +0x2A0: DirectShow graph playing the music
    IBasicAudio* m_pMusicAudio;           // +0x2A4
    unsigned char m_ucUnknown2A8;         // +0x2A8
    char m_pad2A9[3];
    NiPoint3 m_kListenerPosition;         // +0x2AC
    NiPoint3 m_kListenerTop;            // +0x2B8
    NiPoint3 m_kListenerFront;              // +0x2C4
    float m_fListenerAngle;               // +0x2D0: radians, from m_kListenerFront.x/z
    float m_fUnknown2D4;                  // +0x2D4
};
MW_ASSERT_SIZE(AudioController, 0x2D8);

// Stop the music graph and release it. Always inlined: StopMusic, Shutdown and
// FadeOutMusic each contain a full copy.
__forceinline void AudioController::StopMusicGraph() {
    if (m_uiMusicFlags & 2) {
        FUN_006e9a00("Media Stop");
        IMediaControl* pControl;
        if (SUCCEEDED(m_pMusicGraph->QueryInterface(IID_IMediaControl, (void**)&pControl))) {
            pControl->Stop();
            pControl->Release();
            m_uiMusicFlags &= ~2;
        } else {
            FUN_00476e20("Music Error: MediaStop died.");
        }
    }
}

__forceinline void AudioController::ReleaseMusic() {
    if (m_uiMusicFlags & 1) {
        StopMusicGraph();
        m_pMusicAudio->put_Volume(m_lMusicVolumeBefore);
        m_pMusicAudio->Release();
        m_pMusicGraph->Release();
        m_uiMusicFlags = 0;
    }
}

void AudioController::Shutdown() {
    if (!(m_uiFlags & 2)) {
        ReleaseMusic();
        m_pListener->Release();
        m_pPrimaryBuffer->Release();
        m_pDirectSound->Release();
    }
}

bool AudioController::IsDirectSoundAvailable() { return (m_uiFlags & 2) == 0; }

void AudioController::ReleaseSoundBuffer(SoundBuffer* pBuffer) {
    if (pBuffer) {
        if (pBuffer->m_p3DBuffer) pBuffer->m_p3DBuffer->Release();
        if (pBuffer->m_pBuffer) pBuffer->m_pBuffer->Release();
        operator delete(pBuffer->m_pData);
        operator delete(pBuffer);
    }
}

SoundBuffer* AudioController::DuplicateSoundBuffer(SoundBuffer* pSource) {
    if (!pSource) return NULL;
    SoundBuffer* pCopy = new SoundBuffer;
    *pCopy = *pSource;
    if (FAILED(m_pDirectSound->DuplicateSoundBuffer(pSource->m_pBuffer, &pCopy->m_pBuffer))) {
        FUN_006e9a00("DirectSound DuplicateSoundBuffer failed.");
        delete pCopy;
        return NULL;
    }
    if (pCopy->m_dwFlags & DSBCAPS_CTRL3D) {
        if (FAILED(pCopy->m_pBuffer->QueryInterface(IID_IDirectSound3DBuffer, (void**)&pCopy->m_p3DBuffer))) {
            FUN_00476e20("DirectSound QueryInterface (DirectSound3DBuffer) failed.\r\n");
        }
    }
    return pCopy;
}

float AudioController::GetMusicVolume() { return m_fMusicVolume; }

void AudioController::PlaySoundBuffer(SoundBuffer* pBuffer, DWORD dwFlags) {
    if (pBuffer == NULL || pBuffer->m_pBuffer == NULL) return;
    HRESULT hr;
    if (pBuffer->m_dwFlags & DSBCAPS_LOCDEFER) {
        if (SUCCEEDED(pBuffer->m_pBuffer->Play(0, 0, dwFlags | DSBPLAY_TERMINATEBY_DISTANCE))) return;
        hr = pBuffer->m_pBuffer->Play(0, 0, dwFlags | DSBPLAY_TERMINATEBY_TIME);
    } else {
        if (!(m_uiFlags & 4)) {
            m_kCaps.dwSize = sizeof(DSCAPS);
            if (SUCCEEDED(m_pDirectSound->GetCaps(&m_kCaps))) {
                if (pBuffer->m_dwFlags & DSBCAPS_CTRL3D) {
                    if (m_kCaps.dwMaxHw3DAllBuffers > 0 && m_kCaps.dwFreeHw3DAllBuffers == 0) {
                        if (!g_pDataHandler->KillSounds(2)) g_pDataHandler->KillSounds(3);
                        return;
                    }
                } else if (m_kCaps.dwMaxHw3DAllBuffers > 0 && m_kCaps.dwFreeHwMixingAllBuffers == 0) {
                    if (!g_pDataHandler->KillSounds(2)) g_pDataHandler->KillSounds(3);
                    return;
                }
            }
        }
        hr = pBuffer->m_pBuffer->Play(0, 0, dwFlags);
    }
    if (SUCCEEDED(hr)) return;
    FUN_006e9a00("Play Failed: Level 3");
    if (g_pDataHandler) {
        FUN_006e9a00("Play Failed: KillSounds 1");
        if (!g_pDataHandler->KillSounds(1)) {
            FUN_006e9a00("Play Failed: KillSounds 2");
            if (!g_pDataHandler->KillSounds(2)) {
                FUN_006e9a00("Play Failed: KillSounds 3");
                g_pDataHandler->KillSounds(3);
            }
        }
    }
    if (hr != DSERR_BUFFERLOST) {
        FUN_006e9a00("DirectSound Play() failed, unknown cause");
    } else {
        FUN_006e9a00("DirectSound Play() failed: SoundBuffer Lost");
    }
}

void AudioController::StopSoundBuffer(SoundBuffer* pBuffer) {
    if (pBuffer) pBuffer->m_pBuffer->Stop();
}

void AudioController::SetSoundBufferCurrentPosition(SoundBuffer* pBuffer, float fFraction) {
    if (fFraction >= 0.0) {
        s_dwSoundBufferPosition = FloatToInt(pBuffer->m_dwSize * fFraction) & ~3;
        pBuffer->m_pBuffer->SetCurrentPosition(s_dwSoundBufferPosition);
    }
}

void AudioController::SetSoundBufferVolume(SoundBuffer* pBuffer, unsigned char ucVolume) {
    if (pBuffer) {
        long lVolume;
        if (ucVolume == 0) {
            lVolume = DSBVOLUME_MIN;
        } else {
            lVolume = DSBVOLUME_MIN / 3 - (long)(ucVolume * ((DSBVOLUME_MIN / 3) / 255.0f));
        }
        pBuffer->m_ucVolume = ucVolume;
        if (ucVolume < 253) {
            lVolume -= pBuffer->m_lVolumeOffset;
        }
        lVolume = min(lVolume, 0);
        lVolume = max(lVolume, DSBVOLUME_MIN);
        if (pBuffer->m_pBuffer) {
            pBuffer->m_pBuffer->SetVolume(lVolume);
        }
    }
}

void AudioController::SetSoundBufferFrequencyScale(SoundBuffer* pBuffer, float fScale) {
    if (pBuffer) {
        DWORD dwFrequency = pBuffer->m_pFormat->nSamplesPerSec;
        if (dwFrequency >= DSBFREQUENCY_MIN && dwFrequency <= DSBFREQUENCY_MAX) {
            int iFrequency = FloatToInt(dwFrequency * fScale);
            if (iFrequency > DSBFREQUENCY_MIN && iFrequency < DSBFREQUENCY_MAX) {
                pBuffer->m_pBuffer->SetFrequency(iFrequency);
            }
        }
    }
}

void AudioController::SetSoundBufferMinMaxDistance(SoundBuffer* pBuffer, float fMin, float fMax) {
    if (fMin < 1.0f) fMin = 1.0f;
    if (fMax < fMin) fMax = fMin + 10.0f;
    if (pBuffer && pBuffer->m_p3DBuffer) {
        pBuffer->m_p3DBuffer->SetMinDistance(fMin, DS3D_DEFERRED);
        pBuffer->m_p3DBuffer->SetMaxDistance(fMax, DS3D_DEFERRED);
        m_bListenerDirty = true;
    } else {
        // original bug: reached with pBuffer == NULL too
        pBuffer->m_fMinDistance = fMin;
        pBuffer->m_fMaxDistance = fMax;
    }
}

void AudioController::SetSoundBufferPosition(SoundBuffer* pBuffer, const NiPoint3& kPosition) {
    if (pBuffer == NULL || !m_bUnknown001) return;
    float fX = kPosition.x - m_kListenerPosition.x;
    float fY = kPosition.y - m_kListenerPosition.y;
    float fZ = kPosition.z - m_kListenerPosition.z;
    float fDistance = sqrt(fX * fX + fY * fY + fZ * fZ);
    float fAngle = 0.0f;
    if (fX < 0.0f && fY < 0.0f) {
        fY *= -1.0f;
        if (fY != 0.0f) fAngle = atan(fX * -1.0f / fY);
        fAngle = 3.14f - fAngle;
    } else if (fX < 0.0f && fY > 0.0f) {
        fAngle = atan(fX * -1.0f / fY);
    } else if (fX > 0.0f && fY > 0.0f) {
        float fAtan = atan(fX / fY);
        fAngle = 6.28f - fAtan;
    } else if (fX > 0.0f && fY < 0.0f) {
        fY *= -1.0f;
        if (fY != 0.0f) fAngle = atan(fX / fY);
        fAngle += 3.14f;
    }
    if (pBuffer->m_dwFlags & DSBCAPS_CTRL3D) {
        fAngle = m_fListenerAngle - fAngle;
        float fCos = cos(fAngle) * fDistance;
        float fSin = sin(fAngle) * fDistance;
        pBuffer->m_p3DBuffer->SetPosition(fSin, fZ, fCos, DS3D_DEFERRED);
        m_bListenerDirty = true;
        return;
    }
    if (fDistance > 0.1) {
        float fSin = sin(m_fListenerAngle - fAngle);
        long lPan = (long)((fSin < 0.0f ? fSin * fSin * -1.0f : fSin * fSin) * 5000.0f);
        pBuffer->m_pBuffer->SetPan(lPan);
    } else {
        pBuffer->m_pBuffer->SetPan(0);
    }
    float fRatio = pBuffer->m_fMaxDistance / g_pWorldController->FUN_0040f950(0x4D1);
    if (fRatio > 200.0f) {
        pBuffer->m_lVolumeOffset = 0;
    } else if (fRatio > 99.0f) {
        pBuffer->m_lVolumeOffset = (long)(fDistance * 0.5f);
    } else if (fRatio < 10.0f) {
        pBuffer->m_lVolumeOffset = (long)(fDistance * 6.0f);
    } else if (fRatio < 50.0f) {
        pBuffer->m_lVolumeOffset = (long)(fDistance * 4.0f);
    } else {
        pBuffer->m_lVolumeOffset = (long)(fDistance * 3.0f);
    }
    SetSoundBufferVolume(pBuffer, pBuffer->m_ucVolume);
    m_bListenerDirty = true;
}

void AudioController::SetSoundBufferVelocity(SoundBuffer* pBuffer, const NiPoint3& kVelocity) {
    if (pBuffer && pBuffer->m_p3DBuffer && m_bUnknown001) {
        pBuffer->m_p3DBuffer->SetVelocity(kVelocity.x, kVelocity.z, kVelocity.y, DS3D_DEFERRED);
        m_bListenerDirty = true;
    }
}

DWORD AudioController::GetSoundBufferStatus(SoundBuffer* pBuffer) {
    DWORD dwStatus;
    pBuffer->m_pBuffer->GetStatus(&dwStatus);
    return dwStatus;
}

void AudioController::Unknown402eb0(int) {}

// Loudness of the sample being played, for lip sync.
float AudioController::GetSoundBufferAmplitude(SoundBuffer* pBuffer) {
    if (pBuffer->m_pData == NULL) return 0.5f;
    DWORD dwStatus;
    pBuffer->m_pBuffer->GetStatus(&dwStatus);
    if (!(dwStatus & (DSBSTATUS_PLAYING | DSBSTATUS_LOOPING))) return 0.0f;
    DWORD dwPlay;
    if (FAILED(pBuffer->m_pBuffer->GetCurrentPosition(&dwPlay, NULL))) return 0.5f;
    return abs(((short*)pBuffer->m_pData)[dwPlay / 2304]) * (1.0f / 32768.0f);
}

void AudioController::SetListenerDistanceFactor(float fFactor) {
    m_pListener->SetDistanceFactor(fFactor, DS3D_DEFERRED);
    m_bListenerDirty = true;
}

void AudioController::SetListenerDopplerFactor(float fFactor) {
    m_pListener->SetDopplerFactor(fFactor, DS3D_DEFERRED);
    m_bListenerDirty = true;
}

void AudioController::SetListenerRolloffFactor(float fFactor) {
    m_pListener->SetRolloffFactor(fFactor, DS3D_DEFERRED);
    m_bListenerDirty = true;
}

void AudioController::SetListenerVelocity(const NiPoint3& kVelocity) {
    if (m_bUnknown001) {
        // Morrowind is Z-up, DirectSound is Y-up
        m_pListener->SetVelocity(kVelocity.x, kVelocity.z, kVelocity.y, DS3D_DEFERRED);
        m_bListenerDirty = true;
    }
}

void AudioController::SetListenerOrientation(const NiMatrix3& kRotation) {
    if (m_bUnknown001) {
        NiMatrix3 kRot;
        kRot.MakeXRotation(-NI_HALF_PI);
        NiMatrix3 kM = kRotation * kRot;
        m_kListenerFront.x = -kM.GetEntry(1, 0);
        m_bListenerDirty = true;
        m_kListenerFront.y = kM.GetEntry(1, 1);
        m_kListenerFront.z = -kM.GetEntry(1, 2);
        m_kListenerTop.x = -kM.GetEntry(2, 0);
        m_kListenerTop.y = kM.GetEntry(2, 1);
        m_kListenerTop.z = -kM.GetEntry(2, 2);
        m_fUnknown2D4 = kM.GetEntry(2, 2) * 1.57f;
    }
}

void AudioController::SetListenerPosition(const NiPoint3& kPosition) {
    if (m_bUnknown001) {
        m_kListenerPosition.x = kPosition.x;
        m_kListenerPosition.y = kPosition.y;
        m_kListenerPosition.z = kPosition.z;
        m_fListenerAngle = 0.0f;
        if (m_kListenerFront.x < 0.0f && m_kListenerFront.z < 0.0f) {
            m_kListenerFront.x *= -1.0f;
            m_kListenerFront.z *= -1.0f;
            if (m_kListenerFront.z != 0.0f) {
                float fAngle = atan(m_kListenerFront.x / m_kListenerFront.z);
                m_fListenerAngle = fAngle;
            }
            m_fListenerAngle = 3.1415f - m_fListenerAngle;
        } else if (m_kListenerFront.x < 0.0f && m_kListenerFront.z > 0.0f) {
            m_kListenerFront.x *= -1.0f;
            m_fListenerAngle = atan(m_kListenerFront.x / m_kListenerFront.z);
        } else if (m_kListenerFront.x > 0.0f && m_kListenerFront.z > 0.0f) {
            float fAngle = atan(m_kListenerFront.x / m_kListenerFront.z);
            m_fListenerAngle = 6.28f - fAngle;
        } else if (m_kListenerFront.x > 0.0f && m_kListenerFront.z < 0.0f) {
            m_kListenerFront.z *= -1.0f;
            if (m_kListenerFront.z != 0.0f) {
                float fAngle = atan(m_kListenerFront.x / m_kListenerFront.z);
                m_fListenerAngle = fAngle;
            }
            m_fListenerAngle += 3.14f;
        }
        m_bListenerDirty = true;
    }
}

void AudioController::CommitDeferredSettings() {
    if (m_bListenerDirty) {
        m_pListener->CommitDeferredSettings();
        m_bListenerDirty = false;
    } else {
        m_bUnknown001 = true;
    }
}

unsigned char AudioController::GetUnknown18() { return m_ucUnknown018; }

void AudioController::SetUnknown18(unsigned char ucValue) {
    if (ucValue <= 5) m_ucUnknown018 = ucValue;
}

void AudioController::StopMusic() {
    ReleaseMusic();
}

void AudioController::FadeOutMusic(int iDurationMs) {
    m_uiMusicFadeStart = g_pWorldController->m_uiTimeMs;
    m_uiMusicFadeEnd = m_uiMusicFadeStart + iDurationMs;
    DWORD dwNow = m_uiMusicFadeStart;
    while (dwNow <= m_uiMusicFadeEnd && (m_uiMusicFlags & 1) && (m_uiMusicFlags & 2)) {
        dwNow = timeGetTime();
        float fLeft = 1.0f - (float)(dwNow - m_uiMusicFadeStart) / (float)(m_uiMusicFadeEnd - m_uiMusicFadeStart);
        int iVolume = FloatToInt((fLeft * m_fMusicVolume * (1.0f - 0.6f) + 0.6f) * 10000.0f);
        m_pMusicAudio->put_Volume(iVolume + DSBVOLUME_MIN);
    }
    ReleaseMusic();
}

void AudioController::LoadMusic(const char* pcPath) {
    if (_stricmp(m_szCurrentTrack, pcPath) == 0 && (m_uiMusicFlags & 2) && (m_uiMusicFlags & 1)) {
        return;   // already playing this track
    }
    strcpy(m_szCurrentTrack, pcPath);
    ReleaseMusic();
    if (_access(pcPath, 0) == -1) {
        FUN_00477400("Music file not found: %s\r\n", pcPath);
        return;
    }
    if (FAILED(CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER, IID_IGraphBuilder,
                                (void**)&m_pMusicGraph))) {
        FUN_00476e20("Music Error: Can not create filter graph.");
    }
    WCHAR wszPath[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, pcPath, -1, wszPath, MAX_PATH);
    if (FAILED(m_pMusicGraph->RenderFile(wszPath, NULL))) {
        FUN_00476e20("Music Error: Can not play file. %s", pcPath);
    }
    m_pMusicGraph->QueryInterface(IID_IBasicAudio, (void**)&m_pMusicAudio);
    m_pMusicAudio->get_Volume(&m_lMusicVolumeBefore);
    m_uiMusicFlags |= 1;
}

void AudioController::PlayMusic() {
    if (m_uiMusicFlags & 1) {
        IMediaControl* pControl;
        if (SUCCEEDED(m_pMusicGraph->QueryInterface(IID_IMediaControl, (void**)&pControl))) {
            IMediaPosition* pPosition;
            if (SUCCEEDED(m_pMusicGraph->QueryInterface(IID_IMediaPosition, (void**)&pPosition))) {
                pPosition->put_CurrentPosition(0);
            }
            pPosition->Release();   // original bug: released even when the query failed
            HRESULT hr = pControl->Run();
            if (m_uiMusicFlags & 4) {
                pControl->Pause();
            }
            pControl->Release();
            if (SUCCEEDED(hr)) {
                m_uiMusicFlags |= 2;
            }
            FUN_006e9a00("MediaPlay Succeeded");
            return;
        }
        FUN_00476e20("Music Error: MediaPlay died.");
    }
}

void AudioController::PauseMusic() {
    FUN_006e9a00("MediaPause");
    m_uiMusicFlags |= 4;
    if (m_uiMusicFlags & 2) {
        IMediaControl* pControl;
        if (SUCCEEDED(m_pMusicGraph->QueryInterface(IID_IMediaControl, (void**)&pControl))) {
            pControl->Pause();
            pControl->Release();
            m_uiMusicFlags |= 4;
            return;
        }
        FUN_00476e20("Music Error: MediaPause died.");
    }
}

void AudioController::UnpauseMusic() {
    FUN_006e9a00("Media UnPause");
    m_uiMusicFlags &= ~4;
    if (m_uiMusicFlags & 2) {
        IMediaControl* pControl;
        if (SUCCEEDED(m_pMusicGraph->QueryInterface(IID_IMediaControl, (void**)&pControl))) {
            pControl->Run();
            pControl->Release();
            m_uiMusicFlags &= ~4;
            return;
        }
        FUN_00476e20("Music Error: MediaUnPause died.");
    }
}

void AudioController::SetMusicVolume(float fVolume) {
    m_fMusicVolume = fVolume;
    if (fVolume < 0.0f) {
        m_fMusicVolume = 0.0f;
    } else if (fVolume > 1.0f) {
        m_fMusicVolume = 1.0f;
    }
    int iVolume = FloatToInt((m_fMusicVolume * (1.0f - 0.6f) + 0.6f) * 10000.0f);
    if (m_uiMusicFlags & 1) {
        if (m_fMusicVolume < 0.001f) {
            m_pMusicAudio->put_Volume(DSBVOLUME_MIN);
        } else {
            m_pMusicAudio->put_Volume(iVolume + DSBVOLUME_MIN);
        }
    }
}

void AudioController::UpdateMusic() {
    IMediaEvent* pEvent;
    long lEventCode, lParam1, lParam2;
    if (m_szMusicTrack[0] != '\0') {
        unsigned int uiNow = g_pWorldController->m_uiTimeMs;
        if (uiNow <= m_uiMusicFadeEnd && (m_uiMusicFlags & 1) && (m_uiMusicFlags & 2)) {
            float fLeft = 1.0f - (float)(uiNow - m_uiMusicFadeStart) / (float)(m_uiMusicFadeEnd - m_uiMusicFadeStart);
            int iVolume = FloatToInt((fLeft * m_fMusicVolume * (1.0f - 0.6f) + 0.6f) * 10000.0f) + DSBVOLUME_MIN;
            if (m_uiMusicFlags & 1) {
                if (iVolume <= DSBVOLUME_MIN * (1.0f - 0.6f)) {
                    m_pMusicAudio->put_Volume(DSBVOLUME_MIN);
                } else {
                    m_pMusicAudio->put_Volume(iVolume);
                }
            }
        } else {
            LoadMusic(m_szMusicTrack);
            SetMusicVolume(m_fNextMusicVolume);
            m_szMusicTrack[0] = '\0';
            PlayMusic();
        }
    }
    if (m_uiMusicFlags & 2) {
        if (SUCCEEDED(m_pMusicGraph->QueryInterface(IID_IMediaEvent, (void**)&pEvent))) {
            while (SUCCEEDED(pEvent->GetEvent(&lEventCode, &lParam1, &lParam2, 0))) {
                switch (lEventCode) {
                case EC_ACTIVATE:
                    FUN_006e9a00("Music event EC_ACTIVATE");
                    break;
                case EC_BUFFERING_DATA:
                    FUN_006e9a00("Music event EC_BUFFERING_DATA");
                    break;
                case EC_CLOCK_CHANGED:
                    FUN_006e9a00("Music event EC_CLOCK_CHANGED");
                    break;
                case EC_COMPLETE:
                    FUN_006e9a00("Music event EC_COMPLETE");
                    break;
                case EC_DISPLAY_CHANGED:
                    FUN_006e9a00("Music event EC_DISPLAY_CHANGED");
                    break;
                case EC_END_OF_SEGMENT:
                    FUN_006e9a00("Music event EC_END_OF_SEGMENT");
                    break;
                case EC_ERROR_STILLPLAYING:
                    FUN_006e9a00("Music event EC_ERROR_STILLPLAYING");
                    break;
                case EC_ERRORABORT:
                    FUN_006e9a00("Music event EC_ERRORABORT");
                    break;
                case EC_FULLSCREEN_LOST:
                    FUN_006e9a00("Music event EC_FULLSCREEN_LOST");
                    break;
                case EC_NEED_RESTART:
                    FUN_006e9a00("Music event EC_NEED_RESTART");
                    break;
                case EC_NOTIFY_WINDOW:
                    FUN_006e9a00("Music event EC_NOTIFY_WINDOW");
                    break;
                case EC_OLE_EVENT:
                    FUN_006e9a00("Music event EC_OLE_EVENT");
                    break;
                case EC_OPENING_FILE:
                    FUN_006e9a00("Music event EC_OPENING_FILE");
                    break;
                case EC_PALETTE_CHANGED:
                    FUN_006e9a00("Music event EC_PALETTE_CHANGED");
                    break;
                case EC_QUALITY_CHANGE:
                    FUN_006e9a00("Music event EC_QUALITY_CHANGE");
                    break;
                case EC_REPAINT:
                    FUN_006e9a00("Music event EC_REPAINT");
                    break;
                case EC_SEGMENT_STARTED:
                    FUN_006e9a00("Music event EC_SEGMENT_STARTED");
                    break;
                case EC_SHUTTING_DOWN:
                    FUN_006e9a00("Music event EC_SHUTTING_DOWN");
                    break;
                case EC_STARVATION:
                    FUN_006e9a00("Music event EC_STARVATION");
                    break;
                case EC_STREAM_CONTROL_STARTED:
                    FUN_006e9a00("Music event EC_STREAM_CONTROL_STARTED");
                    break;
                case EC_STREAM_CONTROL_STOPPED:
                    FUN_006e9a00("Music event EC_STREAM_CONTROL_STOPPED");
                    break;
                case EC_STREAM_ERROR_STILLPLAYING:
                    FUN_006e9a00("Music event EC_STREAM_ERROR_STILLPLAYING");
                    break;
                case EC_STREAM_ERROR_STOPPED:
                    FUN_006e9a00("Music event EC_STREAM_ERROR_STOPPED");
                    break;
                case EC_USERABORT:
                    FUN_006e9a00("Music event EC_USERABORT");
                    break;
                case EC_VIDEO_SIZE_CHANGED:
                    FUN_006e9a00("Music event EC_VIDEO_SIZE_CHANGED");
                    break;
                case EC_WINDOW_DESTROYED:
                    FUN_006e9a00("Music event EC_WINDOW_DESTROYED");
                    break;
                }
                if (lEventCode > 0 && lEventCode <= EC_ERRORABORT) {
                    StopMusicGraph();
                }
                pEvent->FreeEventParams(lEventCode, lParam1, lParam2);
            }
            pEvent->Release();
        }
    }
}

void AudioController::ChangeMusicTrack(const char* pcPath, int iFadeTime, float fVolume) {
    strcpy(m_szMusicTrack, pcPath);
    m_fNextMusicVolume = fVolume;
    m_uiMusicFadeStart = g_pWorldController->m_uiTimeMs;
    m_uiMusicFadeEnd = m_uiMusicFadeStart + iFadeTime;
}

#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiScreenPolygon)
NI_REGISTER_LOADER(NiCamera)
NI_REGISTER_LOADER(NiClusterAccumulator)
NI_REGISTER_LOADER(NiAlphaAccumulator)
NI_REGISTER_LOADER(NiAlphaProperty)
NI_REGISTER_LOADER(NiAmbientLight)
NI_REGISTER_LOADER(NiSkinData)
NI_REGISTER_LOADER(NiSkinInstance)
NI_REGISTER_LOADER(NiParticlesData)
NI_REGISTER_LOADER(NiParticles)
NI_REGISTER_LOADER(NiAutoNormalParticlesData)
NI_REGISTER_LOADER(NiAutoNormalParticles)
NI_REGISTER_LOADER(NiBillboardNode)
NI_REGISTER_LOADER(NiPalette)
NI_REGISTER_LOADER(NiPixelData)
NI_REGISTER_LOADER(NiBltSource)
NI_REGISTER_LOADER(NiBSPNode)
NI_REGISTER_LOADER(NiCollisionSwitch)
NI_REGISTER_LOADER(NiDirectionalLight)
NI_REGISTER_LOADER(NiDitherProperty)
NI_REGISTER_LOADER(NiSwitchNode)
NI_REGISTER_LOADER(NiFltAnimationNode)
NI_REGISTER_LOADER(NiFogProperty)
NI_REGISTER_LOADER(NiLinesData)
NI_REGISTER_LOADER(NiLines)
NI_REGISTER_LOADER(NiLODNode)
NI_REGISTER_LOADER(NiMaterialProperty)
NI_REGISTER_LOADER(NiPointLight)
NI_REGISTER_LOADER(NiRenderedTexture)
NI_REGISTER_LOADER(NiRendererSpecificProperty)
NI_REGISTER_LOADER(NiRotatingParticlesData)
NI_REGISTER_LOADER(NiRotatingParticles)
NI_REGISTER_LOADER(NiShadeProperty)
NI_REGISTER_LOADER(NiSortAdjustNode)
NI_REGISTER_LOADER(NiSourceTexture)
NI_REGISTER_LOADER(NiSpecularProperty)
NI_REGISTER_LOADER(NiSpotLight)
NI_REGISTER_LOADER(NiStencilProperty)
NI_REGISTER_LOADER(NiStringExtraData)
NI_REGISTER_LOADER(NiTexturingProperty)
NI_REGISTER_LOADER(NiTextureEffect)
NI_REGISTER_LOADER(NiTriShapeData)
NI_REGISTER_LOADER(NiTriShape)
NI_REGISTER_LOADER(NiTriShapeDynamicData)
NI_REGISTER_LOADER(NiTriStripsData)
NI_REGISTER_LOADER(NiTriStrips)
NI_REGISTER_LOADER(NiVertexColorProperty)
NI_REGISTER_LOADER(NiVertWeightsExtraData)
NI_REGISTER_LOADER(NiWireframeProperty)
NI_REGISTER_LOADER(NiZBufferProperty)
