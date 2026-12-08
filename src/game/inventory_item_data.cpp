// Inventory::DeleteItemData.
#include <game/actor.h>
#include <game/item_data.h>

void Inventory::DeleteItemData(BaseObject* pObject, ItemData* pItemData) {
    bool bDone = false;
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack->m_pObject == pObject && pStack->m_pVariables) {
            for (unsigned int i = 0; pStack->m_pVariables && i < pStack->m_pVariables->m_uiSize && !bDone; i++) {
                if (pStack->m_pVariables->m_pData[i] == pItemData) {
                    pStack->m_pVariables->RemoveAndFill(i);
                    delete pItemData;
                    bDone = true;
                    if (pStack->m_pVariables->m_uiSize < 1) {
                        delete pStack->m_pVariables;
                        pStack->m_pVariables = 0;
                    }
                }
            }
        }
        if (bDone) break;
    }
}
