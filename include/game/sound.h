// TES3::Sound: a sound record and the DirectSound buffer it plays through
// (MWSE layout).
#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include <game/object.h>

struct SoundBuffer;

class Sound : public BaseObject {
public:
    Sound();                                     // 0x00510490
    virtual ~Sound();                            // 0x00510500
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x00510610
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x00510680
    void Copy(Sound* pFrom);                     // 0x00510590: working name; drops the buffer
    void LoadBuffer(bool bIs3D);                 // 0x005107e0
    void Release(int iUnused);                   // 0x005109f0
    // Volume 0xFD means the AudioController's default. A buffer made for 3D
    // that is played as 2D is placed on the player.
    bool Play(int iPlaybackFlags, unsigned char ucVolume, float fPitch, bool bIsNot3D);   // 0x00510a40
    bool IsPlaying();                            // 0x00510b80
    bool IsLooping();                            // 0x00510ba0
    void Stop();                                 // 0x00510bc0
    // Both branches call the audio controller's empty stub.
    void SetUnknown10(bool bSet);                // 0x00510bf0
    void SetVolumeRaw(unsigned char ucVolume);   // 0x00510c30

    char m_cUnknown10;                 // +0x10: 1 once constructed
    char m_szID[32];                   // +0x11
    char m_szFilename[32];             // +0x31
    unsigned char m_ucVolume;          // +0x51
    unsigned char m_ucMinDistance;     // +0x52
    unsigned char m_ucMaxDistance;     // +0x53
    SoundBuffer* m_pSoundBuffer;       // +0x54
};
MW_ASSERT_OFFSET(Sound, m_szID, 0x11);
MW_ASSERT_OFFSET(Sound, m_ucVolume, 0x51);
MW_ASSERT_OFFSET(Sound, m_pSoundBuffer, 0x54);
MW_ASSERT_SIZE(Sound, 0x58);

#endif // GAME_SOUND_H
