// TES3::Lockpick: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/lockpick.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/record_script.h>
#include <game/object_type.h>

Lockpick::Lockpick() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_fWeight, 0, 16);   // weight, value, quality and condition
    m_kObjectType.m_iType = OBJECT_TYPE_LOCKPICK;
    SetSharedStrings(true);
}

Lockpick::~Lockpick() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

// The name and icon are left out while empty or the placeholder.
bool Lockpick::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', m_szModel, lstrlenA(m_szModel) + 1);
    if (strlen(m_szName)) pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('TDKL', &m_fWeight, 16);
    if (m_pcScript) pFile->WriteChunkData('IRCS', ((Script*)m_pcScript)->GetObjectID(), lstrlenA(((Script*)m_pcScript)->GetObjectID()) + 1);
    if (m_szIcon[0] && _stricmp("Inventory Image", m_szIcon)) pFile->WriteChunkData('XETI', m_szIcon, lstrlenA(m_szIcon) + 1);
    pFile->EndRecord();
    return true;
}

bool Lockpick::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'KCOL') return false;
    char szID[32];
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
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
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            PhysicalObject::SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'LDOM':
            pFile->ReadChunkData(m_szModel, sizeof(m_szModel));
            break;
        case 'XETI':
            pFile->ReadChunkData(m_szIcon, sizeof(m_szIcon));
            break;
        case 'TDKL':
            pFile->ReadChunkData(&m_fWeight, 16);
            break;
        case 'MANF':
            pFile->ReadChunkData(m_szName, sizeof(m_szName));
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

void Lockpick::ResolveInternalIDs(NonDynamicData* pData) {
    ResolveScriptSlot(m_pcScript, this);
    SetSharedStrings(true);
}

// The 16-byte data block, assigned as a whole.
struct ToolData {
    int m_ai[4];
};

void Lockpick::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'KCOL') {
        Lockpick* p = (Lockpick*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        strcpy(m_szName, pFrom->GetName());
        strcpy(m_szModel, pFrom->GetModelPath());
        strcpy(m_szIcon, pFrom->GetIconPath());
        CopyScriptSlot(m_pcScript, this, pFrom);
        *(ToolData*)&m_fWeight = *(ToolData*)&p->m_fWeight;
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}
