// TES3::Armor: construction and destruction, the slot name and the body
// parts an armour piece shows.
#include <stdlib.h>
#include <string.h>
#include <game/armor.h>
#include <game/body_part_manager.h>
#include <game/data_handler.h>
#include <game/game_setting.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/world_controller.h>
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

Armor::Armor() {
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
    memset(&m_iSlot, 0, 24);   // slot to armour rating
    m_kObjectType.m_iType = OBJECT_TYPE_ARMOR;
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

// The parts and the enchantment hold ids until resolved.
Armor::~Armor() {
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

const char* Armor::GetSlotName() { return g_apcArmorSlotNames[m_iSlot]; }

// Light up to the slot's weight times fLightMaxMod, medium up to
// fMedMaxMod, heavy beyond (with a small tolerance).
int Armor::GetWeightClass() {
    int iSlotWeight = g_aiArmorSlotWeightGMSTs[m_iSlot];
    int iClass = 0;
    if (g_pDataHandler->GetGameSetting(iSlotWeight)->m_lValue * g_pDataHandler->GetGameSetting(GMST_fLightMaxMod)->m_fValue + 0.0005f < m_fWeight) {
        iClass = 1;
        if (g_pDataHandler->GetGameSetting(iSlotWeight)->m_lValue * g_pDataHandler->GetGameSetting(GMST_fMedMaxMod)->m_fValue + 0.0005f < m_fWeight) iClass = 2;
    }
    return iClass;
}

float Armor::CalculateArmorRatingForNPC(NPC* pNPC) {
    if (m_fWeight == 0.0f) return (float)m_uiArmorRating;
    int iClass = GetWeightClass();
    int iSkill = 0;
    switch (iClass) {
    case 0: iSkill = pNPC->m_aucSkills[SKILL_LIGHT_ARMOR]; break;
    case 1: iSkill = pNPC->m_aucSkills[SKILL_MEDIUM_ARMOR]; break;
    case 2: iSkill = pNPC->m_aucSkills[SKILL_HEAVY_ARMOR]; break;
    }
    return (float)m_uiArmorRating * iSkill / g_pDataHandler->GetGameSetting(GMST_iBaseArmorSkill)->m_lValue;
}

// The rating scaled by the wearer's skill for the piece's weight class; a
// weightless piece gives its plain rating.
float Armor::CalculateArmorRating(MobileActor* pMobile) {
    if (m_fWeight == 0.0f) return (float)m_uiArmorRating;
    int iClass = GetWeightClass();
    float fSkill = 0.0f;
    switch (iClass) {
    case 0: fSkill = pMobile->GetSkillValue(SKILL_LIGHT_ARMOR); break;
    case 1: fSkill = pMobile->GetSkillValue(SKILL_MEDIUM_ARMOR); break;
    case 2: fSkill = pMobile->GetSkillValue(SKILL_HEAVY_ARMOR); break;
    }
    return (float)m_uiArmorRating * fSkill / g_pDataHandler->GetGameSetting(GMST_iBaseArmorSkill)->m_lValue;
}

// NOT MATCHING YET (0x004a1280): the original keeps a second pointer (to the
// female part) in ebp and reloads the last argument each time round.
void Armor::SetupBodyParts(BodyPartManager* pManager, int iFemale, bool bFirstPerson) {
    for (int i = 0; i < 7; i++) {
        WearablePart* pPart = &m_akParts[i];
        if (pPart->m_cPart != -1) {
            if (pPart->m_cPart == 0) pManager->RemoveActiveBodyPart(0, 1, true, 0);   // the hair, for a helmet
            BodyPart* pBodyPart = (iFemale == 1 && pPart->m_pFemale) ? pPart->m_pFemale : pPart->m_pMale;
            pManager->SetBodyPartForItem(this, pPart->m_cPart, pBodyPart, bFirstPerson);
        }
    }
}

BodyPart* Armor::GetPartBodyPart(int iFemale, int iIndex) {
    if (iFemale == 1) {
        BodyPart* pPart = m_akParts[iIndex].m_pFemale;
        if (pPart) return pPart;
    }
    return m_akParts[iIndex].m_pMale;
}

bool Armor::IsLeftPartOfPair() {
    switch (m_iSlot) {
    case 2:
    case 6:
    case 9:
        return true;
    }
    return false;
}

void Armor::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pEnchantment) {
        ResolveEnchantmentSlot(m_pEnchantment, pData, "Unable to locate Enchanting '%s'.\r\n");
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

struct ArmorBlock {
    int m_ai[6];
};

void Armor::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'OMRA') {
        Armor* p = (Armor*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        *(ArmorBlock*)&m_iSlot = *(ArmorBlock*)&p->m_iSlot;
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

bool Armor::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    pFile->WriteChunkData('TDOA', &m_iSlot, 24);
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

bool Armor::LoadObjectSpecific(TES3File* pFile) {
    int iRecordTag = pFile->GetFirstSubrecord();
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (iRecordTag != 'OMRA') return false;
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
            case 'TDOA':
                pFile->ReadChunkData(&m_iSlot, 24);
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
                    ReportWarning("Unrecognized TES3ObjectARMO INDX_ID data struct in file '%s'!\r\n", pFile->m_szFileName);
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
