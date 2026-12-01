// TES3::LeveledItem: construction, destruction, adding and removing entries.
#include <stdlib.h>
#include <game/leveled_list.h>

LeveledItem::LeveledItem() {
    PhysicalObject::SetID(0);
    m_kObjectType.m_iType = 0x4956454C;   // LEVI
    m_pItemList = new IteratedList;
    SetSharedStrings(true);
    m_iItemCount = 0;
    m_uiFlags = 0;
    m_cChanceForNothing = 0;
}

// With shared strings the entries are deleted one by one; otherwise the
// list is freed outright (and the delete that follows sees null).
LeveledItem::~LeveledItem() {
    if (GetSharedStrings()) {
        if (m_pItemList->m_uiCount) {
            for (IteratedList::Node* p = m_pItemList->GetFirst(); p; p = m_pItemList->GetNext()) {
                delete (LeveledListNode*)p->m_pData;
                m_pItemList->RemoveNode(p);
            }
        }
    } else {
        void* p = m_pItemList;
        free(p);
        m_pItemList = 0;
    }
    delete m_pItemList;
}

bool LeveledItem::RemoveEntry(BaseObject* pItem, unsigned short usLevel) {
    bool bRemoved = false;
    bool bAnyLevel = (usLevel == 0xFFFF);
    for (IteratedList::Node* p = m_pItemList->GetFirst(); p; p = m_pItemList->GetNext()) {
        LeveledListNode* pEntry = (LeveledListNode*)p->m_pData;
        if ((pEntry->m_usLevel == usLevel || bAnyLevel) && pEntry->m_pObject == pItem) {
            delete pEntry;
            m_pItemList->RemoveNode(p);
            bRemoved = true;
        }
        if (pEntry->m_usLevel > usLevel && !bAnyLevel) break;
    }
    return bRemoved;
}

// False if the object is already there at that level.
bool LeveledItem::InsertEntry(BaseObject* pItem, unsigned short usLevel) {
    int iIndex = 0;
    for (IteratedList::Node* p = m_pItemList->GetFirst(); p; p = m_pItemList->GetNext()) {
        LeveledListNode* pEntry = (LeveledListNode*)p->m_pData;
        if (pEntry->m_usLevel == usLevel && pEntry->m_pObject == pItem) return false;
        if (pEntry->m_usLevel > usLevel) break;
        iIndex++;
    }
    LeveledListNode* pEntry = new LeveledListNode;
    pEntry->m_usLevel = usLevel;
    pEntry->m_pObject = pItem;
    m_pItemList->InsertAt(pEntry, iIndex);
    return true;
}
