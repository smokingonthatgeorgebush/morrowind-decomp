// TES3::Birthsign: the description, read from the source file on demand.
#include <stdlib.h>
#include <game/birthsign.h>
#include <game/data_handler.h>

const char* Birthsign::GetDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) ReadDescription();
    return m_pcDescription;
}

void Birthsign::FreeDescription() {
    if (m_pcDescription && GetSourceMod() && m_uiDescriptionFileOffset) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}
