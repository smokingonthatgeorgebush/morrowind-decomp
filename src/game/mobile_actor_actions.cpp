// MobileActor: the animation controller, equipping and the death script hook.
#include <game/mobile.h>
#include <game/actor.h>
#include <game/wearable_part.h>
#include <game/race.h>
#include <game/clothing.h>
#include <game/armor.h>
#include <game/reference.h>
#include <game/ui.h>

void MobileActor::SetAnimationController(ActorAnimationController* pController) {
    if (m_pActorAnimationController) {
        delete m_pActorAnimationController;
        m_pActorAnimationController = 0;
    }
    m_pActorAnimationController = pController;
}

static inline Actor* ActorOf(MobileActor* pMobile) {
    if (!pMobile->m_pReference) return 0;
    return (Actor*)pMobile->m_pReference->m_pBaseObject;
}

EquipmentStack* MobileActor::AddAndEquipItem(BaseObject* pObject, ItemData* pItemData, int iCount) {
    ActorOf(this)->m_kInventory.AddItem(this, pObject, iCount, false, &pItemData);
    EquipmentStack* pStack = 0;
    ActorOf(this)->EquipItem(pObject, pItemData, &pStack, this);
    if (m_cActorType == 2) UI_AddInventoryTile(pObject, pItemData, iCount);
    return pStack;
}

void MobileActor::SetAIPackage(AIPackageConfig* pConfig) {
    if (!m_pReference) return;
    Actor* pActor = (Actor*)m_pReference->m_pBaseObject;
    if (pActor && pActor->IsActorInstance()) pActor->SetAIPackage((int)pConfig, m_pReference);
}

// Actor flag 0x80000000 (no MWSE name).
static inline bool GetFlagBit31(MobileActor* pActor) { return (pActor->m_uiActorFlags >> 31) & 1; }

// The actor record behind a reference; null without one.
static inline Actor* GetActorOf(Reference* pReference) {
    BaseObject* pObject = pReference;
    if (pReference) pObject = pReference->m_pBaseObject;
    return (Actor*)pObject;
}

// NOT MATCHING YET (0x0052c770): 432 bytes against 510. The original keeps
// the beast-race helmet loop (its flag starts true, so it exits at once, and
// the body is empty) and so keeps pItem live in edi and the armor slot in
// ebx; VC6 drops our loop as dead. The original also gives the clothing and
// armor cases a shared UpdateBipedParts tail and duplicates the weapon call
// per null test. Tried: pointer and index loops with break, continue and
// while forms.
void MobileActor::WearItem(BaseObject* pItem, ItemData* pItemData, bool bAddItem, bool bUpdateGUI) {
    if (!GetActorOf(m_pReference)->m_kInventory.Contains(pItem)) {
        if (!bAddItem) return;
        GetActorOf(m_pReference)->m_kInventory.AddItem(this, pItem, 1, false, 0);
    }
    if (m_cActorType == 2) {
        if (!(GetFlagBit31(this))) {
            UI_EquipInventoryItemToPlayer(pItem, pItemData);
            UpdateOffhand();
            return;
        }
        (!m_pReference ? 0 : (Actor*)m_pReference->m_pBaseObject)->EquipItem(pItem, pItemData, 0, this);
        UpdateOffhand();
        return;
    }
    Actor* pActor = !m_pReference ? 0 : (Actor*)m_pReference->m_pBaseObject;
    pActor->EquipItem(pItem, pItemData, 0, this);
    switch (pItem->m_kObjectType.Get()) {
    case 'TOLC': {
        signed char cSlot = ((Clothing*)pItem)->m_cSlot;
        if (cSlot >= 8 && cSlot <= 9) break;
        if (GetFlagBit31(this)) break;
        m_pReference->UpdateBipedParts();
        break;
    }
    case 'PAEW':
        SetReadiedWeapon(GetActorOf(m_pReference)->GetEquippedWeapon());
        break;
    case 'OMRA': {
        int iSlot = ((Armor*)pItem)->m_iSlot;
        EquipmentStack* pStack = GetActorOf(m_pReference)->GetEquippedArmorBySlot(iSlot);
        if (iSlot == 0) {
            bool bDone = true;
            bool bCoversHead = false;
            if ((GetActorOf(m_pReference)->GetRace()->m_uiFlags >> 1) & 1) {
                WearablePart* pPart = ((Armor*)pItem)->m_akParts;
                for (int i = 0; i < 7; i++, pPart++) {
                    if (bDone) break;
                    if (pPart->m_cPart == 0) bCoversHead = true;
                }
            }
            break;
        }
        if (iSlot == 8) {
            m_pReadiedShield = pStack;
            break;
        }
        if (GetFlagBit31(this)) break;
        m_pReference->UpdateBipedParts();
        break;
    }
    }
    UpdateOffhand();
}
