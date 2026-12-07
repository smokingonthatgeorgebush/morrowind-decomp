// TES3::Door: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/door.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/sound.h>

Door::Door() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    m_pScript = 0;
    g_pcAnimGroupListName = "objDOOR animGroup List";
    m_pOpenSound = 0;
    m_pCloseSound = 0;
    m_kObjectType.m_iType = 0x524F4F44;   // DOOR
    SetSharedStrings(true);
}

Door::~Door() {
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

bool Door::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', SceneObject::GetObjectID(), lstrlenA(SceneObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', m_szModel, lstrlenA(m_szModel) + 1);
    if (strlen(m_szName)) pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (m_pOpenSound) pFile->WriteChunkData('MANS', m_pOpenSound->m_szID, strlen(m_pOpenSound->m_szID) + 1);
    if (m_pCloseSound) pFile->WriteChunkData('MANA', m_pCloseSound->m_szID, strlen(m_pCloseSound->m_szID) + 1);
    pFile->EndRecord();
    return true;
}
