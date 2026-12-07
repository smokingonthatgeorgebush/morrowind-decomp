// TES3::SoundGenerator: the sound a creature makes for one kind of event
// (MWSE layout).
#ifndef GAME_SOUND_GENERATOR_H
#define GAME_SOUND_GENERATOR_H

#include <game/object.h>

class Sound;

class SoundGenerator : public BaseObject {
public:
    SoundGenerator();                          // 0x00511450
    void Copy(SoundGenerator* pFrom);          // 0x005114b0: working name
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x005115f0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x00511500

    char m_szID[32];                   // +0x10
    BaseObject* m_pCreature;           // +0x30
    Sound* m_pSound;                   // +0x34
    int m_iType;                       // +0x38
};
MW_ASSERT_OFFSET(SoundGenerator, m_pSound, 0x34);

#endif // GAME_SOUND_GENERATOR_H
