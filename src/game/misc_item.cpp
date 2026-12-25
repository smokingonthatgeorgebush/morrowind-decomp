// TES3::Misc: construction, destruction and the gold piles' values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <game/misc_item.h>
#include <game/string_buffer.h>
#include <game/util.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/record_script.h>
#include <game/object_type.h>

Misc::Misc() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 12);   // weight, value, flags
    m_kObjectType.m_iType = OBJECT_TYPE_MISC_ITEM;
    SetSharedStrings(true);
}

Misc::~Misc() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

int Misc_GetGoldStackCount(Misc* pMisc) {
    if (pMisc->m_kObjectType.Get() == OBJECT_TYPE_MISC_ITEM) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%s", pMisc->GetObjectID());
        if (!_strnicmp(pcBuffer, "Gold_", 5)) {
            for (int i = 1; i < 5; i++) {
                if (pMisc == g_akGoldData[i].m_pObject) return g_akGoldData[i].m_iValue;
            }
        }
    }
    return 1;
}

bool Misc::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    pFile->WriteChunkData('TDCM', &m_fWeight, 12);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (GetIconPath()[0] && _stricmp("Inventory Image", GetIconPath())) pFile->WriteChunkData('XETI', GetIconPath(), lstrlenA(GetIconPath()) + 1);
    pFile->EndRecord();
    return true;
}

bool Misc::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'CSIM') return false;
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
            PhysicalObject::SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'LDOM':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetModelPath(szID);
            break;
        case 'XETI':
            pFile->ReadChunkData(szID, sizeof(szID));
            TES3_SetStringSlot(&m_pcIcon, szID);
            break;
        case 'TDCM':
            pFile->ReadChunkData(&m_fWeight, 12);
            break;
        case 'MANF':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetName(szID);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

void Misc::ResolveInternalIDs(NonDynamicData* pData) {
    ResolveScriptSlot((char*&)m_pScript, this);
    SetSharedStrings(true);
}

struct MiscBlock {
    int m_ai[3];
};

void Misc::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'CSIM') {
        Misc* p = (Misc*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        *(MiscBlock*)&m_fWeight = *(MiscBlock*)&p->m_fWeight;
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}

// NOT MATCHING YET (0x004a68c0): the original loads the dword and masks al;
// ours is a byte longer. Only returning the masked value through a union of
// an unsigned int and a bool matches; casts, bit fields and a char result do
// not.
bool Misc::IsKey() {
    return m_uiFlags & 1;
}
