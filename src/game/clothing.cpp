// TES3::Clothing: construction, destruction and the slot name.
#include <stdlib.h>
#include <string.h>
#include <game/clothing.h>
#include <game/util.h>
#include <game/record_script.h>
#include <game/record_links.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/script.h>
#include <game/body_part.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/object_type.h>

Clothing::Clothing() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(m_akParts, 0, sizeof(m_akParts));
    for (int i = 0; i < 7; i++) m_akParts[i].m_cPart = -1;
    memset(&m_cSlot, 0, 12);   // slot, weight, value, capacity
    m_kObjectType.m_iType = OBJECT_TYPE_CLOTHING;
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

// The parts and the enchantment hold ids until resolved.
Clothing::~Clothing() {
    if (!GetSharedStrings()) {
        if (m_pEnchantment) free(m_pEnchantment);
        for (int i = 0; i < 7; i++) {
            if (m_akParts[i].m_pMale) free(m_akParts[i].m_pMale);
            m_akParts[i].m_pMale = 0;
            if (m_akParts[i].m_pFemale) free(m_akParts[i].m_pFemale);
            m_akParts[i].m_pFemale = 0;
        }
    }
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

const char* Clothing::GetSlotName() { return g_apcClothingSlotNames[m_cSlot]; }

void Clothing::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pEnchantment) {
        ResolveEnchantmentSlot(m_pEnchantment, pData, "Unable to locate Enchanting '%s'.");
        CheckEnchantmentSlot(m_pEnchantment, this);
    }
    for (int i = 0; i < 7; i++) {
        if (m_akParts[i].m_cPart != -1) {
            char* pcMale = (char*)m_akParts[i].m_pMale;
            if (pcMale) {
                m_akParts[i].m_pMale = (BodyPart*)pData->ResolveObject(pcMale);
                free(pcMale);
            }
            char* pcFemale = (char*)m_akParts[i].m_pFemale;
            if (pcFemale) {
                m_akParts[i].m_pFemale = (BodyPart*)pData->ResolveObject(pcFemale);
                free(pcFemale);
            }
        }
    }
    ResolveScriptSlot((char*&)m_pScript, this);
    SetSharedStrings(true);
}

struct ClothingBlock {
    int m_ai[3];
};

void Clothing::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'TOLC') {
        Clothing* p = (Clothing*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        *(ClothingBlock*)&m_cSlot = *(ClothingBlock*)&p->m_cSlot;
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        if (!GetSharedStrings()) {
            if (m_pEnchantment) {
                free(m_pEnchantment);
                m_pEnchantment = 0;
            }
            FreeWearableParts(m_akParts);
        }
        if (!pFrom->GetSharedStrings()) {
            if (pFrom->GetEnchantment()) {
                char* pcBuffer = g_kThreadSafeStringBuffer.Get();
                strcpy(pcBuffer, (const char*)pFrom->GetEnchantment());
                m_pEnchantment = (Enchantment*)malloc(strlen(pcBuffer) + 1);
                strcpy((char*)m_pEnchantment, pcBuffer);
            }
            for (int i = 0; i < 7; i++) {
                m_akParts[i].m_cPart = p->m_akParts[i].m_cPart;
                DuplicatePartSlot(m_akParts[i].m_pMale, (const char*)p->m_akParts[i].m_pMale);
                DuplicatePartSlot(m_akParts[i].m_pFemale, (const char*)p->m_akParts[i].m_pFemale);
            }
        } else {
            m_pEnchantment = pFrom->GetEnchantment();
            for (int i = 0; i < 7; i++) m_akParts[i] = p->m_akParts[i];
        }
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}

bool Clothing::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    pFile->WriteChunkData('TDTC', &m_cSlot, 12);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (GetIconPath()[0] && _stricmp("Inventory Image", GetIconPath())) pFile->WriteChunkData('XETI', GetIconPath(), lstrlenA(GetIconPath()) + 1);
    for (int i = 0; i < 7; i++) {
        if (m_akParts[i].m_cPart != -1) {
            pFile->WriteChunkData('XDNI', &m_akParts[i].m_cPart, 1);
            if (m_akParts[i].m_pMale) {
                strcpy(pcBuffer, m_akParts[i].m_pMale->GetObjectID());
                pFile->WriteChunkData('MANB', pcBuffer, strlen(pcBuffer));
            }
            if (m_akParts[i].m_pFemale) {
                strcpy(pcBuffer, m_akParts[i].m_pFemale->GetObjectID());
                pFile->WriteChunkData('MANC', pcBuffer, strlen(pcBuffer));
            }
        }
    }
    if (m_pEnchantment) pFile->WriteChunkData('MANE', m_pEnchantment->GetObjectID(), strlen(m_pEnchantment->GetObjectID()) + 1);
    pFile->EndRecord();
    return true;
}

// The 16-byte CTDT of older files.
struct OldClothingData {
    int m_iSlot;
    float m_fWeight;
    int m_iValue;
    int m_iEnchantCapacity;
};

// NOT MATCHING YET (0x004a2fd0): 4 bytes: at the top of the loop the original
// reloads the text buffer before the part pointer, ours the other way round.
// Armor's loader, written the same way, matches. Tried: moving szID, the old
// data struct and the pointer's initialiser.
bool Clothing::LoadObjectSpecific(TES3File* pFile) {
    int iRecordTag = pFile->GetFirstSubrecord();
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (iRecordTag != 'TOLC') return false;
    char szID[32];
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    int iTag = pFile->GetNextSubrecord();
    // Each INDX chunk starts the next part.
    if (iTag) {
        WearablePart* pPart = m_akParts - 1;
        do {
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
                    if (m_pScript) {
                        free(m_pScript);
                        m_pScript = 0;
                    }
                    char* pcText = (char*)malloc(uiSize + 1);
                    pFile->ReadChunkData(pcText, uiSize);
                    pcText[uiSize] = 0;
                    m_pScript = (Script*)pcText;
                }
                break;
            }
            case 'MANB': {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
                if (uiSize) {
                    char* pcText = (char*)malloc(uiSize + 1);
                    pcText[uiSize] = 0;
                    pFile->ReadChunkData(pcText, 0);
                    pPart->m_pMale = (BodyPart*)pcText;
                }
                break;
            }
            case 'LDOM':
                pFile->ReadChunkData(szID, sizeof(szID));
                SetModelPath(szID);
                break;
            case 'MANC': {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
                if (uiSize) {
                    char* pcText = (char*)malloc(uiSize + 1);
                    pcText[uiSize] = 0;
                    pFile->ReadChunkData(pcText, 0);
                    pPart->m_pFemale = (BodyPart*)pcText;
                }
                break;
            }
            case 'MANF':
                pFile->ReadChunkData(szID, sizeof(szID));
                SetName(szID);
                break;
            case 'MANE':
                if (m_pEnchantment) free(m_pEnchantment);
                pFile->ReadChunkData(pcBuffer, 0);
                m_pEnchantment = (Enchantment*)malloc(strlen(pcBuffer) + 1);
                strcpy((char*)m_pEnchantment, pcBuffer);
                break;
            case 'TDTC':
                switch (pFile->m_kCurrentChunkHeader.m_uiSize) {
                default:
                    ReportWarning("Unrecognized OBJ_CLOT data struct in file '%s'!\r\n", pFile->m_szFileName);
                    break;
                case 16: {
                    OldClothingData kOld;
                    pFile->ReadChunkData(&kOld, sizeof(kOld));
                    m_cSlot = kOld.m_iSlot;
                    m_fWeight = kOld.m_fWeight;
                    m_usValue = kOld.m_iValue;
                    m_usEnchantCapacity = kOld.m_iEnchantCapacity;
                    break;
                }
                case 12:
                    pFile->ReadChunkData(&m_cSlot, 12);
                    break;
                }
                break;
            case 'XETI':
                pFile->ReadChunkData(szID, sizeof(szID));
                TES3_SetStringSlot(&m_pcIcon, szID);
                break;
            case 'XDNI': {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
                pPart++;
                switch (uiSize) {
                default:
                    ReportWarning("Unrecognized TES3ObjectCLOT INDX_ID data struct in file '%s'!\r\n", pFile->m_szFileName);
                    break;
                case 4: {
                    int iPart;
                    pFile->ReadChunkData(&iPart, sizeof(iPart));
                    pPart->m_cPart = iPart;
                    break;
                }
                case 1:
                    pFile->ReadChunkData(&pPart->m_cPart, 0);
                    break;
                }
                break;
            }
            }
            if (!pFile->HasNextSubrecord()) break;
            iTag = pFile->GetNextSubrecord();
        } while (iTag);
    }
    return true;
}
