// TES3::Door: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/door.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/sound.h>
#include <game/data_handler.h>
#include <game/string_buffer.h>
#include <game/record_script.h>
#include <game/object_type.h>

Door::Door() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    m_pScript = 0;
    g_pcAnimGroupListName = "objDOOR animGroup List";
    m_pOpenSound = 0;
    m_pCloseSound = 0;
    m_kObjectType.m_iType = OBJECT_TYPE_DOOR;
    SetSharedStrings(true);
}

Door::~Door() {
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

bool Door::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', SceneObject::GetObjectID(), lstrlenA(SceneObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', m_szModel, lstrlenA(m_szModel) + 1);
    if (strlen(m_szName)) pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (m_pOpenSound) pFile->WriteChunkData('MANS', m_pOpenSound->m_szID, strlen(m_pOpenSound->m_szID) + 1);
    if (m_pCloseSound) pFile->WriteChunkData('MANA', m_pCloseSound->m_szID, strlen(m_pCloseSound->m_szID) + 1);
    pFile->EndRecord();
    return true;
}

bool Door::LoadObjectSpecific(TES3File* pFile) {
    int iRecordTag = pFile->GetFirstSubrecord();
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (iRecordTag != 'ROOD') return false;
    char szID[32];
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'IRCS': {
            unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (uiSize) {
                if (m_pScript) {
                    free(m_pScript);
                    m_pScript = 0;
                }
                char* pcScript = (char*)malloc(uiSize + 1);
                pFile->ReadChunkData(pcScript, uiSize);
                pcScript[uiSize] = 0;
                m_pScript = (Script*)pcScript;
            }
            break;
        }
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            SceneObject::SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'LDOM':
            pFile->ReadChunkData(m_szModel, sizeof(m_szModel));
            break;
        case 'MANS':
            pFile->ReadChunkData(pcBuffer, 32);
            m_pOpenSound = g_pDataHandler->m_pNonDynamicData->FindSound(pcBuffer);
            break;
        case 'MANF':
            pFile->ReadChunkData(m_szName, sizeof(m_szName));
            break;
        case 'MANA':
            pFile->ReadChunkData(pcBuffer, 32);
            m_pCloseSound = g_pDataHandler->m_pNonDynamicData->FindSound(pcBuffer);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

void Door::ResolveInternalIDs(NonDynamicData* pData) {
    ResolveScriptSlot((char*&)m_pScript, this);
    SetSharedStrings(true);
}

void Door::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'ROOD') {
        Door* p = (Door*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        strcpy(m_szName, pFrom->GetName());
        ReleaseModelAnimation();
        strcpy(m_szModel, pFrom->GetModelPath());
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        m_pOpenSound = p->m_pOpenSound;
        m_pCloseSound = p->m_pCloseSound;
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}
