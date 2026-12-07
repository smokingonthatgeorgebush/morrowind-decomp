// TES3::StartScript record.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/data_handler.h>
#include <game/script.h>
#include <game/start_script.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

StartScript::StartScript() {
    memset(m_szID, 0, 32);
    m_kObjectType.m_iType = 'RCSS';
    m_pScript = 0;
    SetSharedStrings(true);
}

StartScript::~StartScript() {
    if (!GetSharedStrings()) free(m_pcScriptName);
    m_pcScriptName = 0;
}

// Only a resolved start script can be saved.
bool StartScript::SaveRecordSpecific(TES3File* pFile) {
    if (!GetSharedStrings()) return false;
    WriteFileHeader(pFile);
    if (GetDeleted()) {
        int iDeleted = 1;
        pFile->WriteChunkData('ELED', &iDeleted, 4);
    }
    pFile->WriteChunkData('ATAD', m_szID, lstrlenA(m_szID));
    if (m_pScript) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        strcpy(pcBuffer, m_pScript->GetObjectID());
        pFile->WriteChunkData('EMAN', pcBuffer, strlen(pcBuffer));
    }
    pFile->EndRecord();
    return true;
}

bool StartScript::LoadObjectSpecific(TES3File* pFile) {
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    do {
        switch (pFile->GetNextSubrecord()) {
        case 'EMAN': {
            int iSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (iSize > 0) {
                if (m_pcScriptName) free(m_pcScriptName);
                char* pcName = (char*)malloc(iSize + 1);
                pFile->ReadChunkData(pcName, 0);
                pcName[iSize] = 0;
                m_pcScriptName = pcName;
            }
            break;
        }
        case 'ELED': {
            SetDeleted(true);
            int iDeleted;
            pFile->ReadChunkData(&iDeleted, 4);
            break;
        }
        case 'ATAD':
            memset(m_szID, 0, 32);
            pFile->ReadChunkData(m_szID, 32);
            break;
        }
    } while (pFile->HasNextSubrecord());
    SetSharedStrings(false);
    return true;
}

void StartScript::CopyFrom(StartScript* pFrom) {
    if (!pFrom) return;
    if (!GetSharedStrings()) {
        free(m_pcScriptName);
        m_pcScriptName = 0;
    }
    strcpy(m_szID, pFrom->GetObjectID());
    SetSharedStrings(pFrom->GetSharedStrings());
    if (GetSharedStrings()) {
        m_pScript = pFrom->m_pScript;
    } else {
        char* pcName = pFrom->m_pcScriptName;
        if (pcName) {
            char* pcCopy = (char*)malloc(strlen(pcName) + 1);
            strcpy(pcCopy, pcName);
            m_pcScriptName = pcCopy;
        } else {
            m_pcScriptName = 0;
        }
    }
    SetDeleted(pFrom->GetDeleted());
    SetObjectModified(pFrom->GetModified());
}

void StartScript::ResolveScript(NonDynamicData* pData) {
    if (!GetSharedStrings()) {
        char* pcName = m_pcScriptName;
        if (pcName) {
            m_pScript = pData->FindScriptByName(pcName);
            free(pcName);
        }
        SetSharedStrings(true);
    }
}
