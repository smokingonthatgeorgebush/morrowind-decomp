// TES3::Birthsign: the description, read from the source file on demand.
#include <stdlib.h>
#include <game/birthsign.h>
#include <game/data_handler.h>
#include <string.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/util.h>
#include <game/string_buffer.h>

Birthsign::Birthsign() {
    memset(m_szID, 0, sizeof(m_szID));
    m_pcName = 0;
    m_pcTexturePath = 0;
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcTexturePath, 0);
    m_pcDescription = 0;
    m_kObjectType.m_iType = 'NGSB';
    SetSharedStrings(true);
    m_uiDescriptionFileOffset = 0;
}

Birthsign::~Birthsign() {
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    m_kSpells.RemoveAll();
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcTexturePath, 0);
}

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

// Unless m_bIsSavingOrLoading is set, the description stays on disk and only
// its record's offset is kept.
// NOT MATCHING YET (0x00474840): `this` and pFile swap esi and edi. Tried:
// declaration order and split initialisation of the tag and buffer, an
// unsigned tag, testing the call directly, a local tag for the switch, and
// inline helpers for the description and spell id; and (maintenance round)
// declaring the buffer after the first-subrecord check, which gives 331 bytes
// against 336.
bool Birthsign::LoadObjectSpecific(TES3File* pFile) {
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (pFile->GetFirstSubrecord() != 'NGSB') return false;
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case 'EMAN':
            pFile->ReadChunkData(m_szID, sizeof(m_szID));
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'CSED':
            if (m_pcDescription) free(m_pcDescription);
            if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
                m_uiDescriptionFileOffset = pFile->m_uiFileOffsetNextForm;
                m_pcDescription = 0;
            } else {
                m_pcDescription = (char*)calloc(1, pFile->m_kCurrentChunkHeader.m_uiSize + 1);
                pFile->ReadChunkData(m_pcDescription, 0);
            }
            break;
        case 'MANF':
            pFile->ReadChunkData(pcBuffer, 32);
            TES3_SetStringSlot(&m_pcName, pcBuffer);
            break;
        case 'SCPN': {
            char* pcSpellID = new char[32];
            pFile->ReadChunkData(pcSpellID, 0);
            m_kSpells.m_kList.AddTail(pcSpellID);
            break;
        }
        case 'MANT':
            pFile->ReadChunkData(pcBuffer, 32);
            TES3_SetStringSlot(&m_pcTexturePath, pcBuffer);
            break;
        }
    } while (pFile->HasNextSubrecord());
    SetSharedStrings(false);
    return true;
}

void Birthsign::ResolveSpells(NonDynamicData* pData) {
    if (!GetSharedStrings()) {
        m_kSpells.ResolveIDs(pData, 0);
        SetSharedStrings(true);
    }
}

static inline bool SeekTo(TES3File& kFile, unsigned int uiOffset) {
    return kFile.SetFilePointer(uiOffset);
}

// GetDescription calls this.
void Birthsign::ReadDescription() {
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
    if (kFile.GetFirstSubrecord() != 'NGSB') {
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
