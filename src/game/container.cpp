// TES3::Container: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/container.h>
#include <game/util.h>

Container::Container() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    memset(&m_fCapacity, 0, sizeof(m_fCapacity));
    g_pcAnimGroupListName = "objCONT animGroup List";
    m_kObjectType.m_iType = 0x544E4F43;   // CONT
    SetSharedStrings(true);
}

Container::~Container() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
