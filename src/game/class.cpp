// TES3::Class: the description, read from the source file on demand or set
// by the class-creation menu.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <game/class.h>
#include <game/tes3_file.h>
#include <game/data_handler.h>

const char* Class::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) ReadDescription();
    return m_pcDescription;
}

// A set description has no file offset, so it is never read back or freed
// by FreeDescription.
void Class::SetDescription(const char* pcDescription) {
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    m_uiDescriptionFileOffset = 0;
    if (pcDescription && strlen(pcDescription)) {
        m_pcDescription = (char*)malloc(strlen(pcDescription) + 1);
        strcpy(m_pcDescription, pcDescription);
    }
}

void Class::FreeDescription() {
    if (m_pcDescription && GetSourceMod() && m_uiDescriptionFileOffset) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

// CLDT is the attributes to the services; the description goes without its
// terminator.
bool Class::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('TDLC', m_aiAttributes, 0x3C);
    if (m_pcDescription) pFile->WriteChunkData('CSED', m_pcDescription, strlen(m_pcDescription));
    pFile->EndRecord();
    return true;
}
