// TES3::Region: a region record with its weather chances (MWSE layout).
#ifndef GAME_REGION_H
#define GAME_REGION_H

#include <game/iterated_list.h>
#include <game/object.h>

class LeveledCreature;
class NonDynamicData;
class Sound;

// One ambient sound of a region and its percentage. Working name.
struct RegionSound {
    Sound* m_pSound;              // +0x00
    unsigned char m_ucChance;     // +0x04
};
MW_ASSERT_SIZE(RegionSound, 0x08);

class Region : public BaseObject {
public:
    void SetCurrentWeather(int iWeather) {
        if (iWeather >= 0 && iWeather < 10) m_iCurrentWeatherIndex = iWeather;
    }
    void RandomizeWeather();                   // 0x004812a0
    void ChangeWeather(int iWeather);          // 0x004812f0 (MWSE changeWeather)
    Region();                                  // 0x00480c40
    virtual ~Region();                         // 0x00480d10
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x00480fc0
    // Working names.
    void ResolveSleepCreature(NonDynamicData* pData);   // 0x00480dc0
    void CopyFrom(Region* pFrom);              // 0x00480e10
    bool SetWeatherChance(int iWeather, signed char cChance);   // 0x00481230: true if changed
    Sound* GetRandomSound();                   // 0x00481250
    void ClearSounds();
    RegionSound* FindRegionSound(Sound* pSound);
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x00481310

    char m_szID[32];                           // +0x10
    char m_szName[32];                         // +0x30
    signed char m_acWeatherChances[10];        // +0x50: percentages; the code sign-extends them
    char m_pad5A[2];
    // The creature's name until it is resolved, which sets the shared strings
    // flag.
    union {
        LeveledCreature* m_pSleepCreature;
        char* m_pcSleepCreatureName;
    };                                         // +0x5C
    IteratedList m_kSounds;                    // +0x60: RegionSound*
    int m_iCurrentWeatherIndex;                // +0x74
};
MW_ASSERT_OFFSET(Region, m_acWeatherChances, 0x50);
MW_ASSERT_OFFSET(Region, m_iCurrentWeatherIndex, 0x74);
MW_ASSERT_SIZE(Region, 0x78);

#endif // GAME_REGION_H
