// TES3::Apparatus: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/apparatus.h>

Apparatus::Apparatus() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    memset(&m_iType, 0, 16);   // type, quality, weight, value
    m_pcScript = 0;
    m_kObjectType.m_iType = 0x41505041;   // APPA
    SetSharedStrings(true);
}

Apparatus::~Apparatus() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
