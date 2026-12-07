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

class GameSetting : public BaseObject {
public:
    virtual ~GameSetting();            // 0x004b6e80

    union {
        long m_lValue;
        float m_fValue;
        char* m_pcValue;
    };                                 // +0x10
    long m_lIndex;                     // +0x14: into g_akGameSettingInfo
};
MW_ASSERT_SIZE(GameSetting, 0x18);

#endif // GAME_GAME_SETTING_H
