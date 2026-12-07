// Removing, sorting and creating inventory stacks. Kept apart from inventory.cpp
// because its functions call these.
#include <stdlib.h>
#include <game/actor.h>
#include <game/armor.h>
#include <game/clothing.h>
#include <game/weapon.h>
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

// Negative when the second stack belongs before the first: weapons and
// ammunition, then armor, then clothing, then the rest by record type.
signed char Inventory::CompareStacks(ItemStack* pFirst, ItemStack* pSecond) {
    if (!(m_ucFlags & 1) || !pFirst || !pSecond) return 0;
    signed char cResult = 1;
    int iFirst = pFirst->m_pObject->m_kObjectType.Get();
    int iSecond = pSecond->m_pObject->m_kObjectType.Get();
    switch (iFirst) {
    case 'OMRA':
        switch (iSecond) {
        case 'OMRA': {
            int iA = ((Armor*)pFirst->m_pObject)->m_iSlot;
            int iB = ((Armor*)pSecond->m_pObject)->m_iSlot;
            if (iB > iA) cResult = -1;
            else if (iB == iA) cResult = 0;
            break;
        }
        case 'PAEW':
        case 'OMMA':
        case 'TOLC':
            cResult = -1;
            break;
        }
        break;
    case 'PAEW':
    case 'OMMA':
        switch (iSecond) {
        case 'PAEW':
        case 'OMMA': {
            int iA = ((Weapon*)pFirst->m_pObject)->m_cWeaponType;
            int iB = ((Weapon*)pSecond->m_pObject)->m_cWeaponType;
            if (iB > iA) cResult = -1;
            else if (iB == iA) cResult = 0;
            break;
        }
        }
        break;
    default:
        switch (iSecond) {
        case 'PAEW':
        case 'OMMA':
        case 'OMRA':
        case 'TOLC':
            cResult = -1;
            break;
        default:
            if (iSecond > iFirst) cResult = -1;
            else if (iSecond == iFirst) cResult = 0;
            break;
        }
        break;
    case 'TOLC':
        switch (iSecond) {
        case 'OMMA':
        case 'PAEW':
            cResult = -1;
            break;
        case 'TOLC': {
            int iA = ((Clothing*)pFirst->m_pObject)->m_cSlot;
            int iB = ((Clothing*)pSecond->m_pObject)->m_cSlot;
            if (iB > iA) cResult = -1;
            else if (iB == iA) cResult = 0;
            break;
        }
        }
        break;
    }
    return cResult;
}
