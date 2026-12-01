// TES3::Region: a region record with its weather chances (MWSE layout).
#ifndef GAME_REGION_H
#define GAME_REGION_H

#include <game/iterated_list.h>
#include <game/object.h>

class LeveledCreature;

class Region : public BaseObject {
public:
    void SetCurrentWeather(int iWeather) {
        if (iWeather >= 0 && iWeather < 10) m_iCurrentWeatherIndex = iWeather;
    }
    void RandomizeWeather();                   // 0x004812a0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x00481310

    char m_szID[32];                           // +0x10
    char m_szName[32];                         // +0x30
    signed char m_acWeatherChances[10];        // +0x50: percentages; the code sign-extends them
    char m_pad5A[2];
    LeveledCreature* m_pSleepCreature;         // +0x5C
    IteratedList m_kSounds;                    // +0x60: RegionSound*
    int m_iCurrentWeatherIndex;                // +0x74
};
MW_ASSERT_OFFSET(Region, m_acWeatherChances, 0x50);
MW_ASSERT_OFFSET(Region, m_iCurrentWeatherIndex, 0x74);
MW_ASSERT_SIZE(Region, 0x78);

#endif // GAME_REGION_H
