// TES3::LeveledCreature: construction, destruction, adding and removing entries.
#include <stdlib.h>
#include <game/leveled_list.h>
#include <string.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/actor.h>
#include <game/mobile.h>
#include <game/script.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/world_controller.h>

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

// Picks among the entries at the highest level the player has reached (or at
// every level up to it, with flag 1). Bit 24 of the gameplay flags traces it.
// NOT MATCHING YET (0x004cf870): the original keeps the player's level on the
// stack and the best level and start index in ebx and edi; ours keeps the level
// in ebx (527 bytes vs 530). Tried: declaration orders, the condition inverted
// and reversed, and the level's type.
BaseObject* LeveledCreature::Resolve() {
    if (!GetSharedStrings() || !m_pItemList || !m_pItemList->m_uiCount) return 0;
    if (m_cChanceForNothing > 0) {
        int iRand = TES3_Rand(0);
        int iRoll = iRand % 100;
        if (iRoll < m_cChanceForNothing) {
            if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 0x1000000) {
                ConsolePrintf(g_pWorldController, "ILC '%s' - rand %i, shift %i/%i -NO CREA-", GetObjectID(), iRand, iRoll, 100);
            }
            return 0;
        }
    }
    int iLevel = g_pWorldController->GetMobilePlayer()->m_pNPCInstance->GetLevel();
    int iCount = 1;
    int iBestLevel = 0;
    int iStart = -1;
    int iIndex = 0;
    for (IteratedList::Node* pNode = m_pItemList->GetFirst(); pNode; pNode = m_pItemList->GetNext()) {
        LeveledListNode* pEntry = (LeveledListNode*)pNode->m_pData;
        if (pEntry) {
            int iEntryLevel = pEntry->m_usLevel;
            if (iEntryLevel > iLevel) break;
            if (iEntryLevel > iBestLevel && (!iBestLevel || !(m_uiFlags & 1))) {
                iCount = 1;
                iStart = iIndex;
                iBestLevel = iEntryLevel;
            } else {
                iCount++;
            }
        }
        iIndex++;
    }
    BaseObject* pResult = 0;
    if (iStart != -1) {
        int iRand = TES3_Rand(0);
        int iShift = iRand % iCount;
        BaseObject* pObject = ((LeveledListNode*)m_pItemList->GetAt(iStart + iShift)->m_pData)->m_pObject;
        if (pObject && pObject->m_kObjectType.Get() == 'CVEL') {
            if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 0x1000000) {
                ConsolePrintf(g_pWorldController, "ILC '%s'- '%s' recalc", GetObjectID(), pObject->GetObjectID());
            }
            pResult = ((LeveledCreature*)pObject)->Resolve();
        } else {
            pResult = pObject;
            if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 0x1000000) {
                ConsolePrintf(g_pWorldController, "ILC '%s'- rand %i, shift %i/%i -%s-", GetObjectID(), iRand, iShift, iCount, pObject->GetObjectID());
            }
        }
    } else {
        if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 0x1000000) {
            ConsolePrintf(g_pWorldController, "ILC '%s' failed level check. -NO CREA-", GetObjectID());
        }
    }
    return pResult;
}
