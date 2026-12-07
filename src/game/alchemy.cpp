// TES3::Alchemy: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/alchemy.h>
#include <game/util.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/script.h>

Alchemy::Alchemy() {
    PhysicalObject::SetID(0);
    m_pcName = 0;
    m_pcModel = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcModel, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 0xCC);   // everything after the strings
    m_usFlags |= 1;                // auto-calculated value
    for (int i = 0; i < 8; i++) m_akEffects[i].m_sEffectID = -1;
    m_kObjectType.m_iType = 0x48434C41;   // ALCH
    SetSharedStrings(true);
}

Alchemy::~Alchemy() {
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

struct AlchemyData {
    float m_fWeight;
    int m_iValue;
    int m_iFlags;
};

// NOT MATCHING YET (0x004abc10): the three values copied into the ALDT block
// are loaded and stored in another order (27 bytes). Tried: every assignment
// order, locals, aggregate and constructor initialisation.
bool Alchemy::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    if (strlen(GetModelPath())) pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (GetIconPath()[0] && _stricmp("Inventory Image", GetIconPath())) pFile->WriteChunkData('TXET', GetIconPath(), lstrlenA(GetIconPath()) + 1);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    AlchemyData kData;
    kData.m_fWeight = m_fWeight;
    kData.m_iFlags = m_usFlags;
    kData.m_iValue = m_usValue;
    pFile->WriteChunkData('TDLA', &kData, 12);
    for (int i = 0; i < 8; i++) {
        if (m_akEffects[i].m_sEffectID != -1) pFile->WriteChunkData('MANE', &m_akEffects[i], 24);
    }
    pFile->EndRecord();
    return true;
}
