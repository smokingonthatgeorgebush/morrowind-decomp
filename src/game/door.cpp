// TES3::Door: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/door.h>

Door::Door() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    m_pScript = 0;
    g_pcAnimGroupListName = "objDOOR animGroup List";
    m_pOpenSound = 0;
    m_pCloseSound = 0;
    m_kObjectType.m_iType = 0x524F4F44;   // DOOR
    SetSharedStrings(true);
}

Door::~Door() {
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}
