// TES3::Inventory: the stacks of an actor's or container's items.
#include <stdlib.h>
#include <string.h>
#include <game/actor.h>
#include <game/apparatus.h>
#include <game/item_data.h>
#include <game/misc_item.h>
#include <game/reference.h>
#include <game/tes3_file.h>
#include <game/weapon.h>

// Deleted objects weigh nothing; restocking counts are negative.
float Inventory::CalculateContainedWeight() {
    float fWeight = 0.0f;
    if (!(m_ucFlags & 1)) return 0.0f;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        BaseObject* pObject = pStack->m_pObject;
        bool bDeleted = (pObject->m_uiObjectFlags >> 5) & 1;
        if (!bDeleted) fWeight += pObject->GetWeight() * abs(pStack->m_iCount);
    }
    return fWeight;
}

ItemStack* Inventory::FindItemStack(BaseObject* pObject) {
    if (m_ucFlags & 1) {
        for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
            ItemStack* pStack = (ItemStack*)p->m_pData;
            if (pStack->m_pObject == pObject) return pStack;
        }
        return 0;
    }
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (!_stricmp((const char*)pStack->m_pObject, pObject->GetObjectID())) return pStack;
    }
    return 0;
}

// The memset also wipes the stack list the constructor has just built, vtable
// included, as in the original.
Inventory::Inventory() {
    memset(this, 0, sizeof(Inventory));
    g_pcAnimGroupListName = "container object List";
    m_pInternalLight = 0;
    m_ucFlags = 0;
}

Inventory::~Inventory() {
    RemoveAllStacks();
    m_kItemStacks.Clear();
}

void Inventory::Clear() {
    RemoveAllStacks();
    m_kItemStacks.Clear();
}

int Inventory::GetIndexOf(BaseObject* pObject) {
    if (m_ucFlags & 1) {
        int iIndex = 0;
        for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; iIndex++, p = m_kItemStacks.GetNext()) {
            if (((ItemStack*)p->m_pData)->m_pObject == pObject) return iIndex;
        }
    }
    return -1;
}

int FindItemDataIndex(ItemDataArray* pArray, ItemData* pItemData) {
    if (pArray && pItemData) {
        for (int i = 0; i < (int)pArray->m_uiSize; i++) {
            if (pArray->m_pData[i] == pItemData) return i;
        }
    }
    return -1;
}

// NOT MATCHING YET (0x004997a0): ours reloads the data array through the
// stack, 3 bytes longer. Tried: a local pointer to the stack list, the result
// declared later, no array local, and returning from inside the loop.
ItemData* Inventory::GetItemData(BaseObject* pObject, int iIndex) {
    ItemData* pResult = 0;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        if (((ItemStack*)p->m_pData)->m_pObject == pObject) {
            ItemStack* pStack = (ItemStack*)p->m_pData;
            ItemDataArray* pArray = pStack->m_pVariables;
            if (pArray) pResult = pArray->m_pData[iIndex];
            break;
        }
    }
    return pResult;
}

void Inventory::CopyFrom(const Inventory* pFrom) {
    IteratedList* pList = (IteratedList*)&pFrom->m_kItemStacks;
    RemoveAllStacks();
    if (pFrom->m_ucFlags & 1) {
        m_ucFlags |= 1;
    } else {
        m_ucFlags &= ~1;
    }
    for (IteratedList::Node* p = pList->GetFirst(); p; p = pList->GetNext()) {
        if (m_ucFlags & 1) {
            AddStack((ItemStack*)p->m_pData);
        } else {
            AddStack((ItemStack*)p->m_pData);
        }
    }
    UpdateContentFlags();
}

bool Inventory::Contains(BaseObject* pObject) {
    if (m_ucFlags & 1) {
        for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
            if (((ItemStack*)p->m_pData)->m_pObject == pObject) return true;
        }
    }
    return false;
}

int Inventory::CountItemDataByCondition(int iCondition) {
    int iCount = 0;
    if (!(m_ucFlags & 1)) return 0;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        ItemDataArray* pArray = ((ItemStack*)p->m_pData)->m_pVariables;
        if (pArray) {
            for (unsigned int i = 0; i < pArray->m_uiSize; i++) {
                ItemData* pItemData = pArray->m_pData[i];
                if (pItemData && pItemData->m_iSoul == iCondition) iCount++;
            }
        }
    }
    return iCount;
}

bool IsSoulGem(BaseObject* pObject) {
    if (pObject->m_kObjectType.Get() == 'RFER') pObject = ((Reference*)pObject)->m_pBaseObject;
    if (pObject->m_kObjectType.Get() == 'CSIM') {
        for (int i = 0; i < 6; i++) {
            if (pObject == g_akSoulGemData[i].m_pObject) return true;
        }
    }
    return false;
}

int Inventory::CountSoulGems() {
    int iCount = 0;
    if (!(m_ucFlags & 1)) return 0;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        if (IsSoulGem(((ItemStack*)p->m_pData)->m_pObject)) iCount++;
    }
    return iCount;
}

ItemStack* Inventory::FindStackByCondition(int iCondition) {
    if (m_ucFlags & 1) {
        for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
            ItemStack* pStack = (ItemStack*)p->m_pData;
            ItemDataArray* pArray = pStack->m_pVariables;
            if (pArray) {
                for (unsigned int i = 0; i < pArray->m_uiSize; i++) {
                    ItemData* pItemData = pArray->m_pData[i];
                    if (pItemData && pItemData->m_iSoul == iCondition) return pStack;
                }
            }
        }
    }
    return 0;
}

void Inventory::RemoveItemByCondition(MobileActor* pMobile, int iCondition) {
    if (m_ucFlags & 1) {
        for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
            ItemStack* pStack = (ItemStack*)p->m_pData;
            ItemDataArray* pArray = pStack->m_pVariables;
            if (pArray) {
                for (unsigned int i = 0; i < pArray->m_uiSize; i++) {
                    ItemData* pItemData = pArray->m_pData[i];
                    if (pItemData && pItemData->m_iSoul == iCondition) {
                        RemoveItemData(pMobile, pStack->m_pObject, pItemData);
                        return;
                    }
                }
            }
        }
    }
}

// The strongest ammunition for a bow or crossbow, by chop damage.
ItemStack* Inventory::FindBestAmmo(Weapon* pWeapon) {
    ItemStack* pBest = 0;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack && pStack->m_pObject->m_kObjectType.Get() == 'OMMA') {
            Weapon* pAmmo = (Weapon*)pStack->m_pObject;
            int iDamage = pAmmo->m_ucChopMax;
            int iType = pWeapon->m_cWeaponType;
            switch (pAmmo->m_cWeaponType) {
            case 12:
                if (iType != 9) continue;
                break;
            case 13:
                if (iType != 10) continue;
                break;
            default:
                continue;
            }
            if (!pBest || iDamage > ((Weapon*)pBest->m_pObject)->m_ucChopMax) pBest = pStack;
        }
    }
    return pBest;
}

// NOT MATCHING YET (0x0049b770): 5 bytes long; the best and the candidate
// take each other's registers and the prologue pushes are placed differently.
Apparatus* Inventory::FindBestApparatus(int iType) {
    Apparatus* pBest = 0;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == 'APPA') {
            Apparatus* pApparatus = (Apparatus*)pStack->m_pObject;
            if (pApparatus->m_iType == iType && (!pBest || pBest->GetQuality() < pApparatus->GetQuality())) pBest = pApparatus;
        }
    }
    return pBest;
}

// NOT MATCHING YET (0x0049b7f0): ours keeps the data pointer in a register
// where the original reloads it, and loads pItemData earlier.
void RemoveItemDataFromStack(ItemStack* pStack, ItemData* pItemData, bool bDelete) {
    if (pStack && pStack->m_pVariables && pItemData) {
        ItemDataArray* pArray = pStack->m_pVariables;
        for (int i = 0; i < (int)pArray->m_uiSize; i++) {
            if (pArray->m_pData[i] == pItemData) {
                pArray->RemoveAt(i);
                break;
            }
        }
    }
    if (bDelete) delete pItemData;
}
