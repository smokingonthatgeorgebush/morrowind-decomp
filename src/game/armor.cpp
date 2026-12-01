// TES3::Armor: the slot name and the body parts an armour piece shows.
#include <game/armor.h>
#include <game/body_part_manager.h>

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
