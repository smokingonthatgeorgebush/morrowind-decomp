// TES3::Birthsign: the description, read from the source file on demand.
#include <stdlib.h>
#include <game/birthsign.h>
#include <game/data_handler.h>
#include <string.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/util.h>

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

bool Birthsign::SaveRecordSpecific(TES3File* pFile) {
    if (!GetSharedStrings()) return false;
    WriteFileHeader(pFile);
    if (GetDeleted()) {
        int iDeleted = 0;
        pFile->WriteChunkData('ELED', &iDeleted, 4);
    }
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    if (lstrlenA(m_pcName ? m_pcName : g_szEmptyString)) {
        pFile->WriteChunkData('MANF', m_pcName ? m_pcName : g_szEmptyString,
                              lstrlenA(m_pcName ? m_pcName : g_szEmptyString) + 1);
    }
    if (lstrlenA(m_pcTexturePath ? m_pcTexturePath : g_szEmptyString)) {
        pFile->WriteChunkData('MANT', m_pcTexturePath ? m_pcTexturePath : g_szEmptyString,
                              lstrlenA(m_pcTexturePath ? m_pcTexturePath : g_szEmptyString) + 1);
    }
    if (m_pcDescription) pFile->WriteChunkData('CSED', m_pcDescription, strlen(m_pcDescription) + 1);
    m_kSpells.Save(pFile);
    pFile->EndRecord();
    return true;
}
