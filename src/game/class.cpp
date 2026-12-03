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

// Copies the ID into the name (as the original does), the stats, and a copy
// of the description; also copies the source mod and its file offset.
void Class::Copy(BaseObject* pFrom) {
    Class* pClass = (Class*)pFrom;
    memcpy(m_szName, pFrom->GetObjectID(), 32);
    for (int i = 0; i < 10; i += 2) {
        m_aiSkills[i] = pClass->m_aiSkills[i];
        m_aiSkills[i + 1] = pClass->m_aiSkills[i + 1];
    }
    m_aiAttributes[0] = pClass->m_aiAttributes[0];
    m_aiAttributes[1] = pClass->m_aiAttributes[1];
    m_iSpecialization = pClass->m_iSpecialization;
    m_bPlayable = pClass->m_bPlayable;
    m_uiServices = pClass->m_uiServices;
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) pClass->ReadDescription();
    char* pcDescription = pClass->m_pcDescription;
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    if (pcDescription) {
        int iLength = strlen(pcDescription);
        if (iLength) {
            m_pcDescription = (char*)calloc(1, iLength + 1);
            strcpy(m_pcDescription, pcDescription);
        }
    }
    SetSourceMod(pClass->GetSourceMod());
    m_uiDescriptionFileOffset = pClass->m_uiDescriptionFileOffset;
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
