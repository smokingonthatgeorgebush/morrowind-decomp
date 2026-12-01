// TES3::Skill: the description, read from the source file on demand.
#include <stdlib.h>
#include <game/data_handler.h>
#include <game/skill.h>

const char* Skill::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) ReadDescription();
    return m_pcDescription;
}

void Skill::FreeDescription() {
    if (m_pcDescription && GetSourceMod() && m_uiDescriptionFileOffset) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}
