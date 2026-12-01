// TES3::Enchantment: construction and destruction.
#include <windows.h>
#include <game/tes3_file.h>
#include <string.h>
#include <game/magic.h>
#include <game/util.h>

Enchantment::Enchantment() {
    m_pcObjectID = 0;
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
    memset(&m_ucCastType, 0, 0xCC);   // everything after the id
    m_usFlags |= 1;
    for (int i = 0; i < 8; i++) m_akEffects[i].m_sEffectID = -1;
    m_kObjectType.m_iType = 0x48434E45;   // ENCH
}

Enchantment::~Enchantment() {
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
}

// One ENAM per effect; empty slots (-1) are skipped but the scan
// still covers all 8 slots (the original never breaks out early).
bool Enchantment::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', GetObjectID(), lstrlenA(GetObjectID()) + 1);
    EnchantmentData kData;
    kData.m_iCastType = (signed char)m_ucCastType;
    kData.m_iMaxCharge = m_usMaxCharge;
    kData.m_iChargeCost = m_usChargeCost;
    kData.m_iFlags = m_usFlags;
    pFile->WriteChunkData('TDNE', &kData, sizeof(kData));
    Effect* pEffect = m_akEffects;
    int i = 8;
    do {
        if (pEffect->m_sEffectID != -1) {
            pFile->WriteChunkData('MANE', pEffect, sizeof(Effect));
        }
        pEffect++;
    } while (--i);
    pFile->EndRecord();
    return true;
}
