// Removing, sorting and creating inventory stacks. Kept apart from inventory.cpp
// because its functions call these.
#include <stdlib.h>
#include <game/actor.h>
#include <game/item_data.h>
#include <game/misc_item.h>
#include <game/reference.h>

void Inventory::RemoveStack(ItemStack* pStack, bool bDelete) {
    if (!pStack) return;
    if (bDelete) m_kItemStacks.RemoveData(pStack);
    if (m_ucFlags & 1) {
        if (pStack->m_pVariables) {
            for (unsigned int i = 0; i < pStack->m_pVariables->m_uiSize; i++) {
                ItemData* pItemData = pStack->m_pVariables->Take(i);
                if (pItemData) delete pItemData;
            }
            delete pStack->m_pVariables;
        }
    } else {
        if (pStack->m_pVariables) {
            for (unsigned int i = 0; i < pStack->m_pVariables->m_uiSize; i++) {
                ItemData* pItemData = pStack->m_pVariables->Take(i);
                if (pItemData) {
                    if (pItemData->m_pOwner) free(pItemData->m_pOwner);
                    delete pItemData;
                }
            }
            delete pStack->m_pVariables;
        }
        if (pStack->m_pObject) free(pStack->m_pObject);
    }
    delete pStack;
}

void Inventory::Sort() {
    if (!(m_ucFlags & 1)) return;
    // Everything from pEnd on is already in place.
    IteratedList::Node* pEnd = 0;
    for (;;) {
        bool bSwapped = false;
        IteratedList::Node* pLast = 0;
        for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode != pEnd; pNode = m_kItemStacks.GetNext()) {
            IteratedList::Node* pNext = pNode->m_pNext;
            if (pNext) {
                ItemStack* pFirst = (ItemStack*)pNode->m_pData;
                ItemStack* pSecond = (ItemStack*)pNext->m_pData;
                if (pFirst && pSecond && CompareStacks(pFirst, pSecond) < 0) {
                    m_kItemStacks.SwapNodes(pNode, pNode->m_pNext);
                    bSwapped = true;
                }
                pLast = pNode->m_pNext;
            }
        }
        if (pLast && !pEnd) pEnd = pLast;
        if (!bSwapped) break;
        if (pEnd && pEnd->m_pPrev) pEnd = pEnd->m_pPrev;
    }
}

bool IsGold(PhysicalObject* pObject) {
    BaseObject* pBase = pObject;
    if (pBase->m_kObjectType.Get() == 'RFER') pBase = ((Reference*)pBase)->m_pBaseObject;
    if (pBase->m_kObjectType.Get() == 'CSIM') {
        for (int i = 0; i < 5; i++) {
            if (pBase == g_akGoldData[i].m_pObject) return true;
        }
    }
    return false;
}

void Inventory::AddItemWithCondition(MobileActor* pMobile, int iCondition, BaseObject* pObject) {
    ItemData* pItemData = new ItemData;
    *(int*)&pItemData->m_fCondition = iCondition;
    AddItem(pMobile, pObject, 1, false, &pItemData);
}

void Inventory::RemoveAll() {
    RemoveAllStacks();
}

void Inventory::DestroyAllItemData() {
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack && pStack->m_pVariables) {
            for (unsigned int i = 0; i < pStack->m_pVariables->m_uiSize; i++) {
                ItemData* pItemData = pStack->m_pVariables->m_pData[i];
                if (pItemData) {
                    delete pItemData;
                    pStack->m_pVariables->RemoveAt(i);
                }
            }
            delete pStack->m_pVariables;
            pStack->m_pVariables = 0;
        }
    }
}
