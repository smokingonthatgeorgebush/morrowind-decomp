// TES3::Class: the description, read from the source file on demand or set
// by the class-creation menu.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <game/class.h>
#include <game/debug.h>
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

Class::Class() {
    memset(m_szID, 0, sizeof(m_szID));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_aiAttributes, 0, 0x3C);   // everything up to the description
    for (int i = 0; i < 5; i++) {
        m_aiSkills[i * 2 + 1] = i;
        m_aiSkills[i * 2] = i + 5;
    }
    m_pcDescription = 0;
    m_uiDescriptionFileOffset = 0;
    m_aiAttributes[0] = 0;
    m_aiAttributes[1] = 1;
    m_kObjectType.m_iType = 'SALC';
}

Class::~Class() {
    if (m_pcDescription) free(m_pcDescription);
}

void Class::SetID(const char* pcID) {
    strcpy(m_szID, pcID);
    SetObjectModified(true);
}

bool Class::HasUniquePicks() {
    bool bUnique = true;
    if (m_aiAttributes[0] == m_aiAttributes[1]) bUnique = false;
    for (int i = 0; i < 5 && bUnique; i++) {
        int iMajor = m_aiSkills[i * 2 + 1];
        int iMinor = m_aiSkills[i * 2];
        if (iMajor == iMinor) bUnique = false;
        for (int j = 0; j < 5 && bUnique; j++) {
            if (j != i) {
                if (iMajor == m_aiSkills[j * 2] || iMajor == m_aiSkills[j * 2 + 1]) bUnique = false;
                if (iMinor == m_aiSkills[j * 2 + 1] || iMinor == m_aiSkills[j * 2]) bUnique = false;
            }
        }
    }
    return bUnique;
}

// An older CLDT is four bytes longer; its tail is dropped.
bool Class::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'SALC') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'ELED':
            SetDeleted(true);
            break;
        case 'CSED':
            if (m_pcDescription) free(m_pcDescription);
            if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
                m_uiDescriptionFileOffset = pFile->m_uiFileOffsetNextForm;
                m_pcDescription = 0;
            } else {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize + 1;
                m_pcDescription = (char*)calloc(1, uiSize);
                pFile->ReadChunkData(m_pcDescription, 0);
            }
            break;
        case 'EMAN':
            pFile->ReadChunkData(m_szID, 32);
            break;
        case 'TDLC':
            if (pFile->m_kCurrentChunkHeader.m_uiSize == 0x40) {
                char acData[0x40];
                pFile->ReadChunkData(acData, pFile->m_kCurrentChunkHeader.m_uiSize);
                memcpy(m_aiAttributes, acData, 0x3C);
            } else if (pFile->m_kCurrentChunkHeader.m_uiSize == 0x3C) {
                pFile->ReadChunkData(m_aiAttributes, pFile->m_kCurrentChunkHeader.m_uiSize);
            } else {
                ReportWarning("Unrecognized Class Data format for Class '%s'.", m_szID);
            }
            break;
        case 'MANF':
            pFile->ReadChunkData(m_szName, 32);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    if (!HasUniquePicks()) ReportWarning("Class %s contains invalid data. Make sure all attributes and skills are unique.", m_szID);
    return true;
}

static inline bool SeekTo(TES3File& kFile, unsigned int uiOffset) {
    return kFile.SetFilePointer(uiOffset);
}

// LoadDescription calls this.
void Class::ReadDescription() {
    if (m_pcDescription) return;
    TES3File* pSource = GetSourceMod();
    if (!pSource || !m_uiDescriptionFileOffset) return;
    TES3File kFile(pSource->m_szPath, pSource->m_szFileName, 0);
    StlList* pFiles = g_pDataHandler->m_pNonDynamicData->m_pGameFiles;
    kFile.CollectActiveMods2(pFiles, false);
    if (!kFile.Reopen(0, false)) return;
    if (!SeekTo(kFile, m_uiDescriptionFileOffset)) {
        kFile.Close();
        return;
    }
    if (kFile.GetFirstSubrecord() != 'SALC') {
        kFile.Close();
        return;
    }
    do {
        if (kFile.GetNextSubrecord() == 'CSED') {
            m_pcDescription = (char*)calloc(1, kFile.m_kCurrentChunkHeader.m_uiSize + 1);
            kFile.ReadChunkData(m_pcDescription, 0);
            kFile.Close();
        }
    } while (!m_pcDescription && kFile.HasNextSubrecord());
}
