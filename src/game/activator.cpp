// TES3::Activator: construction and destruction.
#include <stdlib.h>
#include <windows.h>
#include <game/activator.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/util.h>
#include <game/record_script.h>
#include <game/object_type.h>

Activator::Activator() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    g_pcAnimGroupListName = "objACTI animGroup List";
    m_kObjectType.m_iType = OBJECT_TYPE_ACTIVATOR;
    SetSharedStrings(true);
}

Activator::~Activator() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

// By the time it is saved the script is resolved.
bool Activator::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    if (m_pcScript) pFile->WriteChunkData('IRCS', ((Script*)m_pcScript)->GetObjectID(), lstrlenA(((Script*)m_pcScript)->GetObjectID()) + 1);
    pFile->EndRecord();
    return true;
}

void Activator::ResolveInternalIDs(NonDynamicData* pData) {
    ResolveScriptSlot(m_pcScript, this);
    SetSharedStrings(true);
}

void Activator::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'ITCA') {
        PhysicalObject::SetID(pFrom->GetObjectID());
        CopyScriptSlot(m_pcScript, this, pFrom);
        SetSharedStrings(pFrom->GetSharedStrings());
        ReleaseModelAnimation();
        SetModelPath(pFrom->GetModelPath());
        SetName(pFrom->GetName());
    }
}

bool Activator::LoadObjectSpecific(TES3File* pFile) {
    int iFirst = pFile->GetFirstSubrecord();
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    if (iFirst != 'ITCA') return false;
    char szID[32];
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            PhysicalObject::SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'IRCS': {
            unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (uiSize) {
                if (m_pcScript) {
                    free(m_pcScript);
                    m_pcScript = 0;
                }
                char* pcScript = (char*)malloc(uiSize + 1);
                pFile->ReadChunkData(pcScript, uiSize);
                pcScript[uiSize] = 0;
                m_pcScript = pcScript;
            }
            break;
        }
        case 'MANF':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetName(szID);
            break;
        case 'LDOM':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetModelPath(szID);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}
