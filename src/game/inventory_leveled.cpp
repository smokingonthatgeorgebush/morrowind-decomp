// Inventory::ResolveLeveledLists.
#include <stdlib.h>
#include <game/actor.h>
#include <game/leveled_list.h>
#include <game/script.h>
#include <game/ui.h>
#include <game/world_controller.h>

void Inventory::ResolveLeveledLists(MobileActor* pMobile) {
    if (!(m_ucFlags & 1)) return;
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() != 'IVEL') continue;
        LeveledItem* pList = (LeveledItem*)pStack->m_pObject;
        if (pList->m_uiFlags & 1) {
            int iCount = abs(pStack->m_iCount);
            if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_FULL_HELP) {
                ConsolePrintf(g_pWorldController, "Container---%i calculated items", iCount);
            }
            for (; iCount > 0; iCount--) {
                BaseObject* pItem = pList->PickItem();
                if (pItem) {
                    if (pStack->m_iCount > 0) AddItemCount(pMobile, pItem, 1, 0);
                    else AddItemCount(pMobile, pItem, -1, 0);
                }
            }
        } else {
            if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_FULL_HELP) {
                ConsolePrintf(g_pWorldController, "Container---%i duplicate items", pStack->m_iCount);
            }
            BaseObject* pItem = pList->PickItem();
            if (pItem) AddItemCount(pMobile, pItem, pStack->m_iCount, 0);
        }
        pStack->m_iCount = 1;
        RemoveItem(pMobile, pStack->m_pObject, 0);
    }
    Sort();
}
