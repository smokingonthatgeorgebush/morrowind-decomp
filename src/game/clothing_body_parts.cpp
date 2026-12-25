// Clothing: the parts of the body a piece shows and hides.
#include <game/actor.h>
#include <game/body_part_manager.h>
#include <game/clothing.h>

// Robes and skirts first hide (-1) all they cover, in every layer. Belts, rings
// and amulets can't be seen.
void Clothing::SetupBodyParts(BodyPartManager* pManager, int iFemale, bool bFirstPerson) {   // 0x004a38f0
    switch (m_cSlot) {
    case CLOTHING_SLOT_BELT:
    case CLOTHING_SLOT_RING:
    case CLOTHING_SLOT_AMULET:
        return;
    case CLOTHING_SLOT_SKIRT:
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_GROIN, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_RIGHT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_LEFT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_GROIN, true, 0);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_RIGHT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_LEFT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_GROIN, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_RIGHT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_LEFT_UPPER_LEG, true, -1);
        break;
    case CLOTHING_SLOT_ROBE:
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_CHEST, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_GROIN, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_RIGHT_FOREARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_LEFT_FOREARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_RIGHT_UPPER_ARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_LEFT_UPPER_ARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_RIGHT_KNEE, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_LEFT_KNEE, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_RIGHT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_BASE, BODY_PART_LEFT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_CHEST, true, 0);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_GROIN, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_RIGHT_FOREARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_LEFT_FOREARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_RIGHT_UPPER_ARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_LEFT_UPPER_ARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_RIGHT_KNEE, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_LEFT_KNEE, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_RIGHT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_LEFT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_CLOTHING, BODY_PART_SKIRT, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_CHEST, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_GROIN, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_RIGHT_FOREARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_LEFT_FOREARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_RIGHT_UPPER_ARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_LEFT_UPPER_ARM, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_RIGHT_KNEE, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_LEFT_KNEE, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_RIGHT_UPPER_LEG, true, -1);
        pManager->RemoveActiveBodyPart(BODY_LAYER_ARMOR, BODY_PART_LEFT_UPPER_LEG, true, -1);
        break;
    }
    WearablePart* pPart = m_akParts;
    for (int i = 0; i < 7; i++, pPart++) {
        if (pPart->m_cPart == -1) continue;
        if (iFemale == 1 && m_akParts[i].m_pFemale && m_akParts[i].m_pFemale != BODY_PART_HIDDEN) {
            pManager->SetBodyPartForItem(this, pPart->m_cPart, m_akParts[i].m_pFemale, bFirstPerson);
        } else {
            pManager->SetBodyPartForItem(this, pPart->m_cPart, pPart->m_pMale, bFirstPerson);
        }
    }
}
