// TES3::LeveledItem: construction, destruction, adding and removing entries.
#include <stdlib.h>
#include <game/leveled_list.h>
#include <string.h>
#include <windows.h>
#include <game/tes3_file.h>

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

// Saved only while flag bit 3 (GetSharedStrings) is set, as the constructor
// leaves it.
bool LeveledItem::SaveRecordSpecific(TES3File* pFile) {
    if (!GetSharedStrings()) return false;
    int iCount = m_pItemList->m_uiCount;
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('ATAD', &m_uiFlags, 4);
    pFile->WriteChunkData('MANN', &m_cChanceForNothing, 1);
    if (iCount) {
        pFile->WriteChunkData('XDNI', &iCount, 4);
        for (IteratedList::Node* pNode = m_pItemList->GetFirst(); pNode; pNode = m_pItemList->GetNext()) {
            LeveledListNode* pEntry = (LeveledListNode*)pNode->m_pData;
            if (pEntry) {
                pFile->WriteChunkData('MANI', pEntry->m_pObject->GetObjectID(), strlen(pEntry->m_pObject->GetObjectID()) + 1);
                pFile->WriteChunkData('VTNI', &pEntry->m_usLevel, 2);
            }
        }
    }
    pFile->EndRecord();
    return true;
}

// While loading, m_pItemList holds the raw id and level array, which is
// resolved into the list later. A list this object owns is emptied first.
bool LeveledItem::LoadObjectSpecific(TES3File* pFile) {
    LeveledListLoadEntry* pEntries = 0;
    char szID[32];
    if (pFile->GetFirstSubrecord() != 'IVEL') return false;
    int i = 0;
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case 'MANI':
            if (pEntries) pFile->ReadChunkData(pEntries[i].m_szID, 32);
            break;
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            PhysicalObject::SetID(szID);
            break;
        case 'ATAD':
            pFile->ReadChunkData(&m_uiFlags, 4);
            break;
        case 'MANN':
            pFile->ReadChunkData(&m_cChanceForNothing, 1);
            break;
        case 'XDNI':
            pFile->ReadChunkData(&m_iItemCount, 4);
            pEntries = (LeveledListLoadEntry*)malloc(m_iItemCount * sizeof(LeveledListLoadEntry));
            break;
        case 'VTNI':
            if (pEntries) {
                pFile->ReadChunkData(&pEntries[i].m_usLevel, 2);
                i++;
            }
            break;
        }
    } while (pFile->HasNextSubrecord());
    if (GetSharedStrings()) {
        if (m_pItemList->m_uiCount) {
            for (IteratedList::Node* pNode = m_pItemList->GetFirst(); pNode; pNode = m_pItemList->GetNext()) {
                operator delete(pNode->m_pData);
                m_pItemList->RemoveNode(pNode);
            }
        }
    } else {
        free(m_pItemList);
        m_pItemList = 0;
    }
    delete m_pItemList;
    m_pItemList = (IteratedList*)pEntries;
    SetSharedStrings(false);
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    return true;
}
