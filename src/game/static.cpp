// TES3::Static: construction and destruction.
#include <game/static.h>
#include <game/util.h>

Static::Static() {
    m_pcModel = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    m_kObjectType.m_iType = 0x54415453;   // STAT
}

Static::~Static() {
    TES3_SetStringSlot(&m_pcModel, 0);
}
