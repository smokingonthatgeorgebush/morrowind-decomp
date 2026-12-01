// TES3::Enchantment: construction and destruction.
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
