// TES3::Light: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/light.h>
#include <game/util.h>
#include <ni/NiNode.h>

Light::Light() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    m_pSound = 0;
    memset(&m_fWeight, 0, 24);   // weight to flags
    g_pcAnimGroupListName = "objLIGH animGroup List";
    m_kObjectType.m_iType = 0x4847494C;   // LIGH
    m_spSceneNode = 0;
    SetSharedStrings(true);
}

Light::~Light() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings()) {
        free(m_pScript);
        free(m_pSound);
    }
}
