// TES3::Book: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/book.h>
#include <game/util.h>

Book::Book() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 20);   // weight, value, type, skill, capacity
    delete g_pcBookTextCache;
    g_pcBookTextCache = 0;
    m_kObjectType.m_iType = 0x4B4F4F42;   // BOOK
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

Book::~Book() {
    delete g_pcBookTextCache;
    g_pcBookTextCache = 0;
    if (!GetSharedStrings() && m_pEnchantment) free(m_pEnchantment);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}
