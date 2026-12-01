// TES3::Clothing: construction, destruction and the slot name.
#include <stdlib.h>
#include <string.h>
#include <game/clothing.h>
#include <game/util.h>

Clothing::Clothing() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(m_akParts, 0, sizeof(m_akParts));
    for (int i = 0; i < 7; i++) m_akParts[i].m_cPart = -1;
    memset(&m_cSlot, 0, 12);   // slot, weight, value, capacity
    m_kObjectType.m_iType = 0x544F4C43;   // CLOT
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

// The parts and the enchantment hold ids until resolved.
Clothing::~Clothing() {
    if (!GetSharedStrings()) {
        if (m_pEnchantment) free(m_pEnchantment);
        for (int i = 0; i < 7; i++) {
            if (m_akParts[i].m_pMale) free(m_akParts[i].m_pMale);
            m_akParts[i].m_pMale = 0;
            if (m_akParts[i].m_pFemale) free(m_akParts[i].m_pFemale);
            m_akParts[i].m_pFemale = 0;
        }
    }
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

const char* Clothing::GetSlotName() { return g_apcClothingSlotNames[m_cSlot]; }
