// TES3::Armor: construction and destruction, the slot name and the body
// parts an armour piece shows.
#include <stdlib.h>
#include <string.h>
#include <game/armor.h>
#include <game/body_part_manager.h>
#include <game/util.h>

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
