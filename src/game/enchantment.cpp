// TES3::Enchantment: construction and destruction.
#include <windows.h>
#include <game/tes3_file.h>
#include <string.h>
#include <game/magic.h>
#include <game/util.h>
#include <game/book.h>
#include <game/data_handler.h>
#include <game/game_setting.h>
#include <game/object_type.h>

Enchantment::Enchantment() {
    m_pcObjectID = 0;
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
    memset(&m_ucCastType, 0, 0xCC);   // everything after the id
    m_usFlags |= 1;
    for (int i = 0; i < 8; i++) m_akEffects[i].m_sEffectID = -1;
    m_kObjectType.m_iType = OBJECT_TYPE_ENCHANTMENT;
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

// With auto-calculation on, the charge holds a number of uses set by the
// cast type.
void Enchantment::CalculateAutoCost(int iUnused) {
    if (m_usFlags & 1) {
        CalculateEffectCost();
        m_usMaxCharge = m_usChargeCost;
        int iUses = 1;
        switch ((signed char)m_ucCastType) {
        case 0:
            iUses = g_pDataHandler->GetGameSetting(GMST_iMagicItemChargeOnce)->m_lValue;
            break;
        case 1:
            iUses = g_pDataHandler->GetGameSetting(GMST_iMagicItemChargeStrike)->m_lValue;
            break;
        case 2:
            iUses = g_pDataHandler->GetGameSetting(GMST_iMagicItemChargeUse)->m_lValue;
            break;
        case 3:
            iUses = g_pDataHandler->GetGameSetting(GMST_iMagicItemChargeConst)->m_lValue;
            break;
        }
        m_usMaxCharge *= iUses;
    }
}

// NOT MATCHING YET (0x004ab360): 131 bytes for 136; the original keeps two
// separate "return false" tails and sets the book result straight in al.
// Tried: combined and split conditions, break and return forms, a result
// variable, negated tests and a break to a shared tail. (Maintenance round) also
// tried inline helpers for the worn cast types and other forms of the book
// result (129-163 bytes).
bool Enchantment::CanEnchant(Object* pObject) {
    switch (pObject->m_kObjectType.Get()) {
    case 'KOOB':
        if (((Book*)pObject)->m_iBookType) return m_ucCastType == 0;
        break;
    case 'OMRA':
    case 'TOLC':
        if (m_ucCastType && m_ucCastType != 1) return true;
        return false;
    case 'OMMA':
    case 'PAEW':
        if (m_ucCastType && (!pObject->IsProjectile() || m_ucCastType == 1)) return true;
        return false;
    }
    return false;
}

void Enchantment::Copy(BaseObject* pFrom, int iUnused) {
    *(EnchantmentBlock*)&m_ucCastType = *(EnchantmentBlock*)&((Enchantment*)pFrom)->m_ucCastType;
}
