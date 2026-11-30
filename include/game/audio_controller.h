// TES3 AudioController and the types it uses.
#ifndef GAME_AUDIO_CONTROLLER_H
#define GAME_AUDIO_CONTROLLER_H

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

// DirectX 7 values; VC6's own dsound.h predates them.
#ifndef DSBCAPS_LOCDEFER
#define DSBCAPS_LOCDEFER 0x00040000
#endif
// DirectX 7's DSBUFFERDESC (36 bytes, with guid3DAlgorithm); VC6's dsound.h
// has the older 20-byte one. Morrowind was built against the DirectX 7 SDK.
struct DSBUFFERDESC7 {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwBufferBytes;
    DWORD dwReserved;
    LPWAVEFORMATEX lpwfxFormat;
    GUID guid3DAlgorithm;
};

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
    AudioController(HWND hWnd);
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
    unsigned char m_ucUnknown298;         // +0x298: 250
    unsigned char m_ucUnknown299;         // +0x299: 250
    unsigned char m_ucUnknown29A;         // +0x29A: 163
    char m_pad29B;
    long m_lMusicVolumeBefore;            // +0x29C: restored when the music stops
    IGraphBuilder* m_pMusicGraph;         // +0x2A0: DirectShow graph playing the music
    IBasicAudio* m_pMusicAudio;           // +0x2A4
    bool m_bAudioDisabled;                // +0x2A8: Morrowind.ini [General] Disable Audio
    char m_pad2A9[3];
    NiPoint3 m_kListenerPosition;         // +0x2AC
    NiPoint3 m_kListenerTop;            // +0x2B8
    NiPoint3 m_kListenerFront;              // +0x2C4
    float m_fListenerAngle;               // +0x2D0: radians, from m_kListenerFront.x/z
    float m_fUnknown2D4;                  // +0x2D4
};
MW_ASSERT_SIZE(AudioController, 0x2D8);

#endif // GAME_AUDIO_CONTROLLER_H
