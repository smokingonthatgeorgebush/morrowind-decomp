// TES3::Alchemy: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/alchemy.h>
#include <game/util.h>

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
