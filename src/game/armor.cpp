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
    m_kObjectType.m_iType = 0x4F4D5241;   // ARMO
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

// NOT MATCHING YET (0x004a0550): same size; in the part loop the original points
// at the male slot, ours at the female slot (50 bytes). Tried: indexed and
// pointer loops, slot helpers and writing the loop in place.
void Armor::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pEnchantment) {
        ResolveEnchantmentSlot(m_pEnchantment, pData, "Unable to locate Enchanting '%s'.\r\n");
        CheckEnchantmentSlot(m_pEnchantment, this);
    }
    ResolveWearableParts(m_akParts, pData);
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
