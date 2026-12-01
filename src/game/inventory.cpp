// TES3::Inventory: weight and finding an object's stack.
#include <stdlib.h>
#include <string.h>
#include <game/actor.h>

// Deleted objects weigh nothing; restocking counts are negative.
float Inventory::CalculateContainedWeight() {
    float fWeight = 0.0f;
    if (!(m_uiFlags & 1)) return 0.0f;
    for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        BaseObject* pObject = pStack->m_pObject;
        bool bDeleted = (pObject->m_uiObjectFlags >> 5) & 1;
        if (!bDeleted) fWeight += pObject->GetWeight() * abs(pStack->m_iCount);
    }
    return fWeight;
}

ItemStack* Inventory::FindItemStack(BaseObject* pObject) {
    if (m_uiFlags & 1) {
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
