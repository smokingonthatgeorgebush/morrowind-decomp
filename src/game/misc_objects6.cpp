// Game settings.
#include <stdlib.h>
#include <mw/common.h>

struct GameSettingInfo {
    const char* m_pcName;
    char m_pad04[0x10];
};
extern GameSettingInfo DAT_00794800[];

class BaseObject {
public:
    virtual ~BaseObject();
    char m_pad04[0x10 - 4];
};

class GameSetting : public BaseObject {
public:
    virtual ~GameSetting();
    char* m_pcValue;   // +0x10
    int m_iIndex;      // +0x14
};

GameSetting::~GameSetting() {
    if (DAT_00794800[m_iIndex].m_pcName[0] == 's' && m_pcValue) free(m_pcValue);
}

