// Sorting the player's inventory stacks by name before the magic menu lists
// the enchanted items. Working name.
#include <string.h>
#include <game/actor.h>
#include <game/iterated_list.h>
#include <game/object.h>

extern IteratedList g_kBirthSignColumnD;        // 0x007d4328

// A selection sort: by name, then by id. The swap goes through another list
// object; SwapNodes does not use the list it is called on.
void UI_SortItemStacksByName(IteratedList* pStacks) {   // 0x005dfc40
    if (!pStacks->m_uiCount) return;
    IteratedList::Node* pNode = pStacks->GetFirst();
    while (pNode) {
        IteratedList::Node* pNext = pNode->m_pNext;
        IteratedList::Node* pFirst = pNode;
        for (IteratedList::Node* pOther = pNext; pOther; pOther = pOther->m_pNext) {
            ItemStack* pOtherStack = (ItemStack*)pOther->m_pData;
            int iOrder = _stricmp(((ItemStack*)pFirst->m_pData)->m_pObject->GetName(), pOtherStack->m_pObject->GetName());
            if (iOrder > 0) pFirst = pOther;
            else if (iOrder == 0
                     && _stricmp(((ItemStack*)pFirst->m_pData)->m_pObject->GetObjectID(), pOtherStack->m_pObject->GetObjectID()) > 0)
                pFirst = pOther;
        }
        if (pFirst != pNode) g_kBirthSignColumnD.SwapNodes(pNode, pFirst);
        pNode = pNext;
    }
}
