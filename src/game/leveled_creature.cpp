// TES3::LeveledCreature: adding and removing entries.
#include <game/leveled_list.h>

bool LeveledCreature::RemoveEntry(BaseObject* pCreature, unsigned short usLevel) {
    bool bRemoved = false;
    bool bAnyLevel = (usLevel == 0xFFFF);
    for (IteratedList::Node* p = m_pItemList->GetFirst(); p; p = m_pItemList->GetNext()) {
        LeveledListNode* pEntry = (LeveledListNode*)p->m_pData;
        if ((pEntry->m_usLevel == usLevel || bAnyLevel) && pEntry->m_pObject == pCreature) {
            delete pEntry;
            m_pItemList->RemoveNode(p);
            bRemoved = true;
        }
        if (pEntry->m_usLevel > usLevel && !bAnyLevel) break;
    }
    return bRemoved;
}

// False if the object is already there at that level.
bool LeveledCreature::InsertEntry(BaseObject* pCreature, unsigned short usLevel) {
    int iIndex = 0;
    for (IteratedList::Node* p = m_pItemList->GetFirst(); p; p = m_pItemList->GetNext()) {
        LeveledListNode* pEntry = (LeveledListNode*)p->m_pData;
        if (pEntry->m_usLevel == usLevel && pEntry->m_pObject == pCreature) return false;
        if (pEntry->m_usLevel > usLevel) break;
        iIndex++;
    }
    LeveledListNode* pEntry = new LeveledListNode;
    pEntry->m_usLevel = usLevel;
    pEntry->m_pObject = pCreature;
    m_pItemList->InsertAt(pEntry, iIndex);
    return true;
}
