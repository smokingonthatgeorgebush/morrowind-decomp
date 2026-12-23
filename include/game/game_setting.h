// TES3::GameSetting (GMST) and the table describing every setting (MWSE
// layouts). A setting's type is the first letter of its name: s, i or f.
#ifndef GAME_GAME_SETTING_H
#define GAME_GAME_SETTING_H

#include <game/object.h>

struct GameSettingInfo {
    const char* m_pcName;              // +0x00
    const char* m_pcDefaultString;     // +0x04
    int m_iDefaultInt;                 // +0x08
    float m_fDefaultFloat;             // +0x0C
    int m_iType;                       // +0x10
};
MW_ASSERT_SIZE(GameSettingInfo, 0x14);

extern GameSettingInfo g_akGameSettingInfo[];   // 0x00794800

// Index of a setting in NonDynamicData::m_ppGameSettings.
const int GMST_sDefaultCellname = 952;
const int GMST_fMagicDetectRefreshRate = 0x5AE;
const int GMST_fHandToHandReach = 0x45B;
const int GMST_fProjectileMaxSpeed = 0x460;
const int GMST_fTargetSpellMaxSpeed = 0x463;
const int GMST_iGreetDuration = 0x4A8;

class GameSetting : public BaseObject {
public:
    GameSetting(long lIndex);          // 0x004b6d80
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004b6ec0
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x004b6fa0
    virtual ~GameSetting();            // 0x004b6e80

    union {
        long m_lValue;
        float m_fValue;
        char* m_pcValue;
    };                                 // +0x10
    long m_lIndex;                     // +0x14: into g_akGameSettingInfo
};
MW_ASSERT_SIZE(GameSetting, 0x18);

const int GAME_SETTING_COUNT = 1521;

// Every setting, in table order (NonDynamicData::m_ppGameSettings). Working
// names.
struct GameSettingTable {
    GameSettingTable();                // 0x004b7050
    ~GameSettingTable();               // 0x004b70c0
    void ScaleSettings();              // 0x004b70e0

    GameSetting* m_apSettings[GAME_SETTING_COUNT];
};

#endif // GAME_GAME_SETTING_H
