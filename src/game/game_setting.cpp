// TES3::GameSetting: destruction (string settings own their value).
#include <stdlib.h>
#include <game/game_setting.h>

GameSetting::~GameSetting() {
    if (g_akGameSettingInfo[m_lIndex].m_pcName[0] == 's' && m_pcValue) free(m_pcValue);
}
