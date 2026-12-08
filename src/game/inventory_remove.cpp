// Taking items out of an inventory.
#include <stdlib.h>
#include <game/actor.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/ui.h>
#include <game/world_controller.h>

// The stacks the player has picked out (not identified yet).
extern IteratedList DAT_007d3b30;

void UI_UpdateContainerContents(int iUnknown);   // 0x005e3070: working name

// The alchemy menu must not keep apparatus that is gone.
static inline void ForgetApparatus(BaseObject* pObject) {
    if (pObject->m_kObjectType.Get() == 'APPA') {
        for (int i = 0; i < 4; i++) {
            if (g_pWorldController->GetMobilePlayer()->m_apLastUsedApparatus[i] == pObject) {
                g_pWorldController->GetMobilePlayer()->m_apLastUsedApparatus[i] = 0;
            }
        }
    }
}

// NOT MATCHING YET (0x00499170): register allocation and the inlined array
// removal differ (441 vs 506 bytes).
void Inventory::RemoveItemData(MobileActor* pMobile, BaseObject* pObject, ItemData* pItemData) {
    ForgetApparatus(pObject);
    if (pMobile) {
        Statistic* pEncumbrance = &pMobile->m_kEncumbrance;
        if (pItemData) {
            pEncumbrance->ModCurrentWithCaps(pObject->GetWeight() * pItemData->m_iCount * -1.0f, false, false, false);
        } else {
            pEncumbrance->ModCurrentWithCaps(pObject->GetWeight() * -1.0f, false, false, false);
        }
        if (pMobile == g_pWorldController->GetMobilePlayer()) UI_UpdateEncumbrance();
    }
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack->m_pObject == pObject) {
            int iRemaining = abs(pStack->m_iCount) - 1;
            if (!iRemaining) {
                m_kItemStacks.RemoveData(pStack);
                if (pItemData) delete pItemData;
                if (pStack->m_pVariables) delete pStack->m_pVariables;
                delete pStack;
            } else {
                ItemDataArray* pArray = pStack->m_pVariables;
                if (pArray) {
                    for (int i = 0; i < (int)pArray->m_uiSize; i++) {
                        if (pArray->m_pData[i] == pItemData) {
                            pArray->RemoveAndFill(i);
                            if (pItemData) delete pItemData;
                            break;
                        }
                    }
                }
                if (pStack->m_iCount < 0) iRemaining = -iRemaining;
                pStack->m_iCount = iRemaining;
            }
            break;
        }
    }
    if (GetFlagBit(1) || GetFlagBit(2)) UpdateContentFlags();
    if (pMobile) UpdateInternalLight(pMobile);
}

// NOT MATCHING YET (0x00499370): register allocation and the inlined array
// removal differ (450 vs 474 bytes).
ItemData* Inventory::RemoveItem(MobileActor* pMobile, BaseObject* pObject, unsigned int uiIndex) {
    ItemData* pResult = 0;
    ForgetApparatus(pObject);
    if (pMobile) {
        Statistic* pEncumbrance = &pMobile->m_kEncumbrance;
        pEncumbrance->ModCurrentWithCaps(pObject->GetWeight() * -1.0f, false, false, false);
        if (pMobile == g_pWorldController->GetMobilePlayer()) UI_UpdateEncumbrance();
    }
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack->m_pObject == pObject) {
            if (abs(pStack->m_iCount) <= 1) {
                m_kItemStacks.RemoveData(pStack);
                if (pMobile == g_pWorldController->GetMobilePlayer()) DAT_007d3b30.RemoveData(pStack);
                if (pStack->m_pVariables) {
                    pResult = pStack->m_pVariables->TakeAndFill(uiIndex);
                    if (pStack->m_pVariables) delete pStack->m_pVariables;
                }
                delete pStack;
            } else {
                int iRemaining = abs(pStack->m_iCount) - 1;
                if (pStack->m_iCount < 0) iRemaining = -iRemaining;
                pStack->m_iCount = iRemaining;
                if (pStack->m_pVariables) pResult = pStack->m_pVariables->TakeAndFill(uiIndex);
            }
            break;
        }
    }
    if (GetFlagBit(1) || GetFlagBit(2)) UpdateContentFlags();
    if (pMobile) UpdateInternalLight(pMobile);
    return pResult;
}

// NOT MATCHING YET (0x00499550): register allocation and the inlined array
// removal differ (570 vs 578 bytes).
int Inventory::RemoveItemCount(MobileActor* pMobile, BaseObject* pObject, ItemData* pItemData, int iCount,
                               bool bDeleteItemData) {
    int iHeld = 0;
    bool bFound = false;
    if (pMobile) {
        pMobile->m_kEncumbrance.ModCurrentWithCaps(pObject->GetWeight() * iCount * -1.0f, false, false, false);
        if (pMobile == g_pWorldController->GetMobilePlayer()) UI_UpdateEncumbrance();
    }
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack->m_pObject == pObject) {
            if (pStack->m_pVariables) {
                for (unsigned int i = 0; i < pStack->m_pVariables->m_uiSize && !bFound; i++) {
                    ItemData* pEntry = pStack->m_pVariables->m_pData[i];
                    if (iCount <= 1 && pEntry == pItemData) {
                        pStack->m_pVariables->RemoveAndFill(i);
                        bFound = true;
                    }
                    if (pEntry) iHeld++;
                }
                if (pStack->m_pVariables->m_uiSize < 1) {
                    if (pStack->m_pVariables) delete pStack->m_pVariables;
                    pStack->m_pVariables = 0;
                }
            }
            if (iCount < 1) iCount = 1;
            int iRemaining = pStack->m_iCount;
            if (bFound) {
                if (iRemaining < 0) iRemaining++;
                else iRemaining--;
            } else {
                if (iRemaining < 0) iRemaining += iCount;
                else iRemaining -= iCount;
            }
            pStack->m_iCount = iRemaining;
            if (!iRemaining) {
                m_kItemStacks.RemoveData(pStack);
                if (pObject && pObject->GetEnchantment() && g_pWorldController
                    && g_pWorldController->GetMobilePlayer() && g_pWorldController->GetMobilePlayer()->m_pNPCInstance
                    && this == &g_pWorldController->GetMobilePlayer()->m_pNPCInstance->m_kInventory) {
                    UI_UpdateContainerContents(0);
                }
                if (pMobile == g_pWorldController->GetMobilePlayer()) DAT_007d3b30.RemoveData(pStack);
                if (bDeleteItemData && pStack->m_pVariables) {
                    delete pStack->m_pVariables;
                    pStack->m_pVariables = 0;
                }
                delete pStack;
            }
        }
    }
    if (GetFlagBit(1) || GetFlagBit(2)) UpdateContentFlags();
    if (pMobile) UpdateInternalLight(pMobile);
    return iCount;
}
