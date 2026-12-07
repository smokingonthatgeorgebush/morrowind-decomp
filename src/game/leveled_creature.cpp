// TES3::LeveledCreature: construction, destruction, adding and removing entries.
#include <stdlib.h>
#include <game/leveled_list.h>
#include <string.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/data_handler.h>
#include <game/debug.h>

LeveledCreature::LeveledCreature() {
    PhysicalObject::SetID(0);
    m_kObjectType.m_iType = 0x4356454C;   // LEVC
    m_pItemList = new IteratedList;
    m_iItemCount = 0;
    m_uiFlags = 0;
    m_cChanceForNothing = 0;
    SetSharedStrings(true);
}

// With shared strings the entries are deleted one by one; otherwise the
// list is freed outright (and the delete that follows sees null).
LeveledCreature::~LeveledCreature() {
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

// Saved only while flag bit 3 (GetSharedStrings) is set, as the constructor
// leaves it.
bool LeveledCreature::SaveRecordSpecific(TES3File* pFile) {
    if (!GetSharedStrings()) return false;
    int iCount = m_pItemList->m_uiCount;
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', SceneObject::GetObjectID(), lstrlenA(SceneObject::GetObjectID()) + 1);
    pFile->WriteChunkData('ATAD', &m_uiFlags, 4);
    pFile->WriteChunkData('MANN', &m_cChanceForNothing, 1);
    if (iCount) {
        pFile->WriteChunkData('XDNI', &iCount, 4);
        for (IteratedList::Node* pNode = m_pItemList->GetFirst(); pNode; pNode = m_pItemList->GetNext()) {
            LeveledListNode* pEntry = (LeveledListNode*)pNode->m_pData;
            if (pEntry) {
                pFile->WriteChunkData('MANC', pEntry->m_pObject->GetObjectID(), strlen(pEntry->m_pObject->GetObjectID()) + 1);
                pFile->WriteChunkData('VTNI', &pEntry->m_usLevel, 2);
            }
        }
    }
    pFile->EndRecord();
    return true;
}

// While loading, m_pItemList holds the raw id and level array, which is
// resolved into the list later. A list this object owns is emptied first.
bool LeveledCreature::LoadObjectSpecific(TES3File* pFile) {
    LeveledListLoadEntry* pEntries = 0;
    char szID[32];
    if (pFile->GetFirstSubrecord() != 'CVEL') return false;
    int i = 0;
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case 'MANC':
            if (pEntries) pFile->ReadChunkData(pEntries[i].m_szID, 32);
            break;
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            SceneObject::SetID(szID);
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

// A resolved list is copied entry by entry; an unresolved one as its raw array.
// NOT MATCHING YET (0x004cf5c0): 6 bytes, scratch registers only (ours uses cl and
// edx where the original reuses eax). Tried: early return, other casts of
// pFrom, an id local, and helper forms of the cleanup and the copy loop.
void LeveledCreature::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom) {
        LeveledCreature* pList = (LeveledCreature*)pFrom;
        m_uiFlags = pList->m_uiFlags;
        m_cChanceForNothing = pList->m_cChanceForNothing;
        SceneObject::SetID(pFrom->GetObjectID());
        m_iItemCount = pList->m_iItemCount;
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
        SetSharedStrings(pFrom->GetSharedStrings());
        if (GetSharedStrings()) {
            m_pItemList = new IteratedList;
            IteratedList* pEntries = pList->m_pItemList;
            if (pEntries->m_uiCount) {
                for (IteratedList::Node* pNode = pEntries->GetFirst(); pNode; pNode = pEntries->GetNext()) {
                    LeveledListNode* pNew = new LeveledListNode;
                    LeveledListNode* pEntry = (LeveledListNode*)pNode->m_pData;
                    pNew->m_usLevel = pEntry->m_usLevel;
                    pNew->m_pObject = pEntry->m_pObject;
                    m_pItemList->AddTail(pNew);
                }
            }
        } else {
            void* pEntries = malloc(m_iItemCount * sizeof(LeveledListLoadEntry));
            memcpy(pEntries, pList->m_pItemList, m_iItemCount * sizeof(LeveledListLoadEntry));
            m_pItemList = (IteratedList*)pEntries;
        }
    }
}

// Turns the id and level array read from the file into the entry list.
void LeveledCreature::ResolveInternalIDs(NonDynamicData* pData) {
    if (!GetSharedStrings()) {
        LeveledListLoadEntry* pEntries = (LeveledListLoadEntry*)m_pItemList;
        m_pItemList = new IteratedList;
        for (int i = 0; i < m_iItemCount; i++) {
            LeveledListNode* pNew = new LeveledListNode;
            pNew->m_usLevel = pEntries[i].m_usLevel;
            pNew->m_pObject = g_pDataHandler->m_pNonDynamicData->ResolveObject(pEntries[i].m_szID);
            if (!pNew->m_pObject) {
                ReportWarning("Unable to locate creature '%s' in Leveled Creature '%s'.", pEntries[i].m_szID, SceneObject::GetObjectID());
                delete pNew;
            } else {
                pNew->m_pObject->VirtualSlot128();
                m_pItemList->AddTail(pNew);
            }
        }
        free(pEntries);
        SetSharedStrings(true);
    }
}
