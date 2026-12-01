// TES3::Weapon: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/util.h>
#include <game/weapon.h>

Weapon::Weapon() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 0x20);   // weight to the material flags
    m_kObjectType.m_iType = 0x50414557;   // WEAP
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

Weapon::~Weapon() {
    if (!GetSharedStrings() && m_pEnchantment) free(m_pEnchantment);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}
