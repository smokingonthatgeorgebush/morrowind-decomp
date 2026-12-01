// TES3::Lockpick: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/lockpick.h>

Lockpick::Lockpick() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_fWeight, 0, 16);   // weight, value, quality and condition
    m_kObjectType.m_iType = 0x4B434F4C;   // LOCK
    SetSharedStrings(true);
}

Lockpick::~Lockpick() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
