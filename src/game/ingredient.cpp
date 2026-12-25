// TES3::Ingredient: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/ingredient.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/debug.h>
#include <game/record_script.h>
#include <game/object_type.h>

Ingredient::Ingredient() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_fWeight, 0, 0x38);   // weight, value and the effects
    int i;
    for (i = 0; i < 4; i++) m_aiEffects[i] = -1;
    for (i = 0; i < 4; i++) m_aiEffectSkillIDs[i] = -1;
    for (i = 0; i < 4; i++) m_aiEffectAttributeIDs[i] = -1;
    m_kObjectType.m_iType = OBJECT_TYPE_INGREDIENT;
    SetSharedStrings(true);
}

Ingredient::~Ingredient() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

bool Ingredient::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', m_szModel, lstrlenA(m_szModel) + 1);
    if (strlen(m_szName)) pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('TDRI', &m_fWeight, 56);
    if (m_pcScript) pFile->WriteChunkData('IRCS', ((Script*)m_pcScript)->GetObjectID(), lstrlenA(((Script*)m_pcScript)->GetObjectID()) + 1);
    if (m_szIcon[0] && _stricmp("Inventory Image", m_szIcon)) pFile->WriteChunkData('XETI', m_szIcon, lstrlenA(m_szIcon) + 1);
    pFile->EndRecord();
    return true;
}

bool Ingredient::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'RGNI') return false;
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
        case 'TDRI':
            if (pFile->m_kCurrentChunkHeader.m_uiSize == 56) {
                pFile->ReadChunkData(&m_fWeight, pFile->m_kCurrentChunkHeader.m_uiSize);
            } else if (pFile->m_kCurrentChunkHeader.m_uiSize == 60) {
                // an older layout with four more bytes, which are dropped
                char acData[60];
                pFile->ReadChunkData(acData, pFile->m_kCurrentChunkHeader.m_uiSize);
                memcpy(&m_fWeight, acData, 56);
            } else {
                ReportWarning("Unrecognized Ingredient Data Format.");
            }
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

void Ingredient::ResolveInternalIDs(NonDynamicData* pData) {
    ResolveScriptSlot(m_pcScript, this);
    SetSharedStrings(true);
}

void Ingredient::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'RGNI') {
        Ingredient* p = (Ingredient*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        strcpy(m_szName, pFrom->GetName());
        strcpy(m_szModel, pFrom->GetModelPath());
        strcpy(m_szIcon, pFrom->GetIconPath());
        CopyScriptSlot(m_pcScript, this, pFrom);
        memcpy(&m_fWeight, &p->m_fWeight, 0x38);   // weight, value and effects
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}
