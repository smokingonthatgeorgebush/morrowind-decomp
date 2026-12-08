// MobileActor::ModGoldHeld.
#include <stdlib.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline void DeleteStack(Inventory* pInventory, ItemStack* pStack) {
    pInventory->m_kItemStacks.RemoveData(pStack);
    delete pStack->m_pVariables;
    delete pStack;
}

static inline int GetGoldCount(Actor* pActor) {
    int iResult = 0;
    Inventory* pInventory = &pActor->m_kInventory;
    if (pInventory) {
        ItemStack* pStack = pInventory->FindItemStack(g_pGoldItem);
        if (pStack) iResult = abs(pStack->m_iCount);
    }
    return iResult;
}

void MobileActor::ModGoldHeld(int iAmount) {
    Inventory* pInventory = &((Actor*)m_pReference->m_pBaseObject)->m_kInventory;
    if (pInventory) {
        ItemStack* pStack = pInventory->FindItemStack(g_pGoldItem);
        if (pStack && pStack->m_iCount > 0) {
            if (iAmount < 0 && abs(pStack->m_iCount) + iAmount <= 0) {
                DeleteStack(pInventory, pStack);
            } else {
                pStack->m_iCount += iAmount;
            }
        } else if (iAmount > 0) {
            if (!pStack || pStack->m_iCount > 0) pInventory->AddItemCount(this, g_pGoldItem, iAmount, 0);
        }
    }
    if (m_cActorType == 2) {
        ItemStack* pStack = pInventory->FindItemStack(g_pGoldItem);
        if (pStack && pStack->m_iCount <= 0) {
            iAmount = pStack->m_iCount;
            DeleteStack(pInventory, pStack);
        }
        if (!GetGoldCount((Actor*)m_pReference->m_pBaseObject)) {
            NonDynamicData* pRecords = g_pDataHandler->m_pNonDynamicData;
            UI_ShowItemRemovedMessage(pRecords->ResolveObject("gold_001"), 0, abs(iAmount));
        } else {
            g_pWorldController->m_pInventoryData->ClearIcons(2);
            MobileNPC* pPlayer = (MobileNPC*)g_pWorldController->GetMobilePlayer();
            g_pWorldController->m_pInventoryData->AddInventoryItems(&((Actor*)pPlayer->m_pNPCInstance)->m_kInventory, 2);
            UI_UpdateInventoryTiles();
        }
    }
}
