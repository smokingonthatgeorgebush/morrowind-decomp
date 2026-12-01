// TES3::Activator: construction and destruction.
#include <stdlib.h>
#include <game/activator.h>
#include <game/util.h>

Activator::Activator() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    g_pcAnimGroupListName = "objACTI animGroup List";
    m_kObjectType.m_iType = 0x49544341;   // ACTI
    SetSharedStrings(true);
}

Activator::~Activator() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
