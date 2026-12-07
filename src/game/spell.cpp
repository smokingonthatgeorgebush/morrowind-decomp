// TES3::Spell: construction, destruction and the school of the effect the
// caster is worst at.
#include <string.h>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/util.h>
#include <windows.h>
#include <game/tes3_file.h>

Spell::Spell() {
    m_pcName = 0;
    m_pcObjectID = 0;
    TES3_SetStringSlot(&m_pcName, 0);
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
    memset(&m_cCastType, 0, 0xC8);   // everything after the name
    m_usSpellFlags |= 1;
    for (int i = 0; i < 8; i++) m_akEffects[i].m_sEffectID = -1;
    m_kObjectType.m_iType = 0x4C455053;   // SPEL
}

Spell::~Spell() {
    TES3_SetStringSlot(&m_pcName, 0);
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
}

int Spell::GetLeastProficientSchool(MobileActor* pMobile) {
    Effect* pEffect = GetLeastProficientEffect(pMobile);
    if (pEffect && pEffect->m_sEffectID != -1) {
        NonDynamicData* pNonDynamicData = g_pDataHandler->m_pNonDynamicData;
        MagicEffect* pMagicEffect = pNonDynamicData->GetMagicEffect(pEffect->m_sEffectID);
        if (pMagicEffect) return pMagicEffect->m_iSchool;
    }
    return -1;
}

// SPDT widens the cast type, cost and flags to three ints.
bool Spell::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', GetObjectID(), lstrlenA(GetObjectID()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    int aiData[3];
    aiData[0] = m_cCastType;
    aiData[1] = m_usMagickaCost;
    aiData[2] = m_usSpellFlags;
    pFile->WriteChunkData('TDPS', aiData, sizeof(aiData));
    for (int i = 0; i < 8; i++) {
        if (m_akEffects[i].m_sEffectID != -1) pFile->WriteChunkData('MANE', &m_akEffects[i], sizeof(Effect));
    }
    pFile->EndRecord();
    return true;
}
