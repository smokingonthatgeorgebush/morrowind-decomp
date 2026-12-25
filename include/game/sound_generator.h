// TES3::SoundGenerator: the sound a creature makes for one kind of event
// (MWSE layout).
#ifndef GAME_SOUND_GENERATOR_H
#define GAME_SOUND_GENERATOR_H

#include <game/object.h>

class Sound;

// What a creature's sound is for: SoundGenerator::m_iType, and
// NonDynamicData::GetCreatureSound's argument (MWSE).
enum SoundGeneratorType {
    SOUND_GENERATOR_LEFT_FOOT = 0,
    SOUND_GENERATOR_RIGHT_FOOT = 1,
    SOUND_GENERATOR_SWIM_LEFT = 2,
    SOUND_GENERATOR_SWIM_RIGHT = 3,
    SOUND_GENERATOR_MOAN = 4,
    SOUND_GENERATOR_ROAR = 5,
    SOUND_GENERATOR_SCREAM = 6,
    SOUND_GENERATOR_LAND = 7
};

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
