// MobileActor: taking a light out in the dark.
#include <game/armor.h>
#include <game/cell.h>
#include <game/combat_session.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/iterated_list.h>
#include <game/mobile_actor_base.h>
#include <game/object_type.h>
#include <game/util.h>
#include <game/world_controller.h>

static inline Actor* GetActorObject(MobileActor* pActor) { return (Actor*)pActor->m_pReference->m_pBaseObject; }

static inline IteratedList* GetStacksOf(MobileActor* pActor) {
    if (!pActor->m_pReference) return 0;
    return pActor->m_pReference->m_pBaseObject->GetItemStacks();
}

static inline ItemData* GetFirstItemData(ItemStack* pStack) {
    ItemData* pItemData = 0;
    if (pStack->m_pVariables) pItemData = pStack->m_pVariables->m_pData[0];
    return pItemData;
}

// In a fight only next to a one-handed or thrown weapon, without a shield.
static inline bool HasHandForLight(MobileActor* pActor) {
    bool bHandFree = true;
    if (pActor->GetActorBit(16)) {
        if (pActor->m_pReadiedShield) bHandFree = false;
        if (!pActor->m_pCombatSession || !pActor->m_pCombatSession->IsOffhandFree(pActor->m_pReadiedWeapon) || !bHandFree) return false;
    }
    return true;
}

// Outside, more and more actors want one in the course of the evening.
static inline bool WantsLight() {
    bool bLight = false;
    Cell* pInterior = g_pDataHandler->m_pCurrentInteriorCell;
    if (!pInterior || pInterior->BehavesAsExterior()) {
        int iRoll = TES3_Rand(0) % 10;
        float fHour = g_pWorldController->m_pGvarGameHour->m_fValue;
        if ((fHour < 6.0f || fHour > 20.24f) && iRoll > 0) bLight = true;
        if (fHour > 20.18f && iRoll > 2) bLight = true;
        if (fHour > 20.12f && iRoll > 4) bLight = true;
        if (fHour > 20.06f && iRoll > 6) bLight = true;
        if (fHour > 20.0f && iRoll > 8) bLight = true;
    } else {
        bLight = true;
    }
    return bLight;
}

// Only actors that can walk carry one, and in a fight only with a free hand.
// Without use for it, the light makes room for a shield again.
void MobileActor::UpdateCarriedLight() {   // 0x00524e40
    if (!GetActorObject(this)->CanWalk()) return;
    if (HasHandForLight(this) && !GetMovementBit(11) && IsInDarkness()) {
        if (GetActorBit(19) || !WantsLight()) return;
        if (!m_pTorchSlot) {
            IteratedList* pStacks = GetStacksOf(this);
            IteratedList::Node* pSavedCursor = pStacks->m_pCursor;
            for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
                ItemStack* pStack = (ItemStack*)p->m_pData;
                if (pStack && pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
                    WearItem(pStack->m_pObject, GetFirstItemData(pStack), false, false);
                    m_uiActorFlags &= ~0x80000;
                    break;
                }
            }
            pStacks->m_pCursor = pSavedCursor;
        }
        m_uiActorFlags = (m_uiActorFlags & ~0x80) | 0x80000;
    } else if (m_pTorchSlot && m_pTorchSlot->m_pObject) {
        GetActorBaseInline()->UnequipItem(m_pTorchSlot->m_pObject, true, this, true, m_pTorchSlot->m_pItemData);
        m_uiActorFlags &= ~0x80000;
        if (!m_pReadiedShield) {
            IteratedList* pStacks = GetStacksOf(this);
            IteratedList::Node* pSavedCursor = pStacks->m_pCursor;
            for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
                ItemStack* pStack = (ItemStack*)p->m_pData;
                if (pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_ARMOR && ((Armor*)pStack->m_pObject)->m_iSlot == ARMOR_SLOT_SHIELD) {
                    WearItem(pStack->m_pObject, GetFirstItemData(pStack), false, false);
                    break;
                }
            }
            pStacks->m_pCursor = pSavedCursor;
        }
        if (m_pReadiedShield) WearItem(m_pReadiedShield->m_pObject, m_pReadiedShield->m_pItemData, false, false);
    }
}
