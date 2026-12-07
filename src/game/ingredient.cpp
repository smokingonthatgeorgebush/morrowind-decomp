// TES3::Ingredient: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/ingredient.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>

Ingredient::Ingredient() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_fWeight, 0, 0x38);   // weight, value and the effects
    int i;
    for (i = 0; i < 4; i++) m_aiEffects[i] = -1;
    for (i = 0; i < 4; i++) m_aiEffectSkillIDs[i] = -1;
    for (i = 0; i < 4; i++) m_aiEffectAttributeIDs[i] = -1;
    m_kObjectType.m_iType = 0x52474E49;   // INGR
    SetSharedStrings(true);
}

Ingredient::~Ingredient() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

bool Ingredient::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', m_szModel, lstrlenA(m_szModel) + 1);
    if (strlen(m_szName)) pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('TDRI', &m_fWeight, 56);
    if (m_pcScript) pFile->WriteChunkData('IRCS', ((Script*)m_pcScript)->GetObjectID(), lstrlenA(((Script*)m_pcScript)->GetObjectID()) + 1);
    if (m_szIcon[0] && _stricmp("Inventory Image", m_szIcon)) pFile->WriteChunkData('XETI', m_szIcon, lstrlenA(m_szIcon) + 1);
    pFile->EndRecord();
    return true;
}
