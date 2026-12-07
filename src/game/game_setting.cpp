// TES3::GameSetting: the settings and their records. A string setting owns
// its value.
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <game/game_setting.h>
#include <game/tes3_file.h>

// Starts from the table's default.
GameSetting::GameSetting(long lIndex) {
    m_lIndex = lIndex;
    switch (tolower(g_akGameSettingInfo[m_lIndex].m_pcName[0])) {
    case 's':
        m_pcValue = (char*)calloc(1, strlen(g_akGameSettingInfo[m_lIndex].m_pcDefaultString) + 1);
        strcpy(m_pcValue, g_akGameSettingInfo[m_lIndex].m_pcDefaultString);
        break;
    case 'i':
        m_lValue = g_akGameSettingInfo[m_lIndex].m_iDefaultInt;
        break;
    case 'f':
        m_fValue = g_akGameSettingInfo[m_lIndex].m_fDefaultFloat;
        break;
    }
    m_kObjectType.m_iType = 'TSMG';
}

GameSetting::~GameSetting() {
    if (g_akGameSettingInfo[m_lIndex].m_pcName[0] == 's' && m_pcValue) free(m_pcValue);
}

bool GameSetting::SaveRecordSpecific(TES3File* pFile) {
    if (tolower(g_akGameSettingInfo[m_lIndex].m_pcName[0]) == 's' && !m_pcValue) return false;
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', g_akGameSettingInfo[m_lIndex].m_pcName, strlen(g_akGameSettingInfo[m_lIndex].m_pcName));
    switch (tolower(g_akGameSettingInfo[m_lIndex].m_pcName[0])) {
    case 's':
        if (m_pcValue && *m_pcValue) pFile->WriteChunkData('VRTS', m_pcValue, strlen(m_pcValue));
        break;
    case 'i':
        pFile->WriteChunkData('VTNI', &m_lValue, 4);
        break;
    case 'f':
        pFile->WriteChunkData('VTLF', &m_fValue, 4);
        break;
    }
    pFile->EndRecord();
    return true;
}

bool GameSetting::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'TSMG') return false;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'VTNI':
            pFile->ReadChunkData(&m_lValue, 0);
            break;
        case 'VTLF':
            pFile->ReadChunkData(&m_fValue, 0);
            break;
        case 'VRTS':
            if (m_pcValue) free(m_pcValue);
            {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize + 1;
                m_pcValue = (char*)calloc(1, uiSize);
            }
            pFile->ReadChunkData(m_pcValue, 0);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

GameSettingTable::GameSettingTable() {
    for (int i = 0; i < GAME_SETTING_COUNT; i++) m_apSettings[i] = new GameSetting(i);
}

GameSettingTable::~GameSettingTable() {
    for (int i = 0; i < GAME_SETTING_COUNT; i++) delete m_apSettings[i];
}

void GameSettingTable::ScaleSettings() {
    m_apSettings[1205]->m_fValue *= 1.0f / 90.0f;
    m_apSettings[1206]->m_fValue *= 1.0f / 90.0f;
    m_apSettings[1207]->m_fValue *= 1.0f / 90.0f;
    m_apSettings[1208]->m_fValue *= 1.0f / 90.0f;
    m_apSettings[1211]->m_fValue *= 1.0f / 90.0f;
    m_apSettings[1212]->m_fValue *= 1.0f / 90.0f;
}
