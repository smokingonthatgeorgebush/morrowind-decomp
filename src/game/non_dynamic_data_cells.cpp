// NonDynamicData: searching the loaded cells and game files.
#include <stdio.h>
#include <stdlib.h>
#include <game/actor.h>
#include <game/cell.h>
#include <game/iterated_list.h>
#include <game/race.h>
#include <game/body_part.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>
#include <game/string_buffer.h>
#include <game/debug.h>
#include <string.h>
#include <game/container.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/stl_list.h>
#include <game/tes3_file.h>

void NonDynamicData::CloseGameFiles() {
    for (StlList::Node* p = m_pGameFiles->GetHead(); p; p = m_pGameFiles->GetNextNode(p)) {
        TES3File* pFile = (TES3File*)p->m_pData;
        if (pFile) pFile->Close();
    }
}

Reference* NonDynamicData::FindReferenceInWorld(BaseObject* pObject) {
    Reference* pDeleted = 0;
    for (StlList::Node* p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        Reference* pReference = pCell->FindReferenceOfObject(pObject, false);
        if (pReference) {
            if (!pReference->GetDeleted()) return pReference;
            Reference* pLive = pCell->FindReferenceOfObject(pObject, true);
            if (pLive) return pLive;
            if (!pDeleted) pDeleted = pReference;
        }
    }
    return pDeleted;
}

Reference* NonDynamicData::FindFirstInstanceOfObjectID(const char* pcID) {
    BaseObject* pObject = m_pAllObjectsById->Find(pcID);
    if (!pObject) return 0;
    Reference* pResult = FindReferenceInWorld(pObject);
    if (!pResult || pResult->GetDeleted()) {
        int iType = pObject->m_kObjectType.Get();
        if (iType == 'AERC' || iType == 'TNOC' || iType == '_CPN') {
            char acInstanceID[40];
            sprintf(acInstanceID, "%s00000000", pcID);
            pObject = m_pAllObjectsById->Find(acInstanceID);
            if (pObject) {
                Reference* pInstance = FindReferenceInWorld(pObject);
                if (pInstance) pResult = pInstance;
            }
        }
    }
    return pResult;
}

StlList::Node* NonDynamicData::FindExteriorCellNode(int iGridX, int iGridY) {
    for (StlList::Node* p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        if (!pCell->IsInterior() && pCell->GetExteriorGridX() == iGridX && pCell->GetExteriorGridY() == iGridY) return p;
    }
    return 0;
}

int NonDynamicData::CountGameFiles(int iKind) {
    int iCount = 0;
    for (StlList::Node* p = m_pGameFiles->GetHead(); p; p = m_pGameFiles->GetNextNode(p)) {
        TES3File* pFile = (TES3File*)p->m_pData;
        switch (iKind) {
        case 1:
            if (pFile->GetFlag01() && pFile->GetToLoad()) iCount++;
            break;
        case 2:
            if (pFile->GetFlag01() || pFile->GetFlag40()) break;
        case 0:
            if (pFile->GetToLoad()) iCount++;
            break;
        case 3:
            if (!pFile->GetFlag01() && pFile->GetFlag08()) iCount++;
            break;
        case 4:
            if (pFile->GetFlag40()) iCount++;
            break;
        }
    }
    return iCount;
}

// The object's record type, read through a call (the object is passed).
inline int ObjectType(BaseObject* pObject) { return pObject->m_kObjectType.Get(); }

// MWSE EmptyInventory (object flag 0x2000).
inline bool IsEmptyInventory(BaseObject* pObject) { return (pObject->m_uiObjectFlags >> 13) & 1; }

void NonDynamicData::RespawnContainers() {
    Object* pObject = (Object*)m_pObjects->GetHead();
    while (pObject) {
        Object* pNext = pObject->GetNextInList();
        if (pObject->m_kObjectType.Get() == 'TNOC' && pObject->IsActorInstance() && pObject->IsRespawn()) {
            Actor* pInstance = (Actor*)pObject;
            Reference* pReference = (Reference*)pInstance->m_pReferenceToThis;
            if (pReference) {
                ResetReferenceToContainer(pInstance->GetBaseActor(), pReference);
                pReference->m_pBaseObject = pInstance->GetBaseActor();
                pReference->SetEmptyInventory(false);
            }
            pInstance->GetBaseActor()->m_iCloneCount = 0;
            m_pAllObjectsById->Remove(pInstance->GetObjectID());
            delete pInstance;
        }
        pObject = pNext;
    }
    for (StlList::Node* pNode = m_pCells->GetHead(); pNode; pNode = m_pCells->GetNextNode(pNode)) {
        Cell* pCell = (Cell*)pNode->m_pData;
        if (!pCell) continue;
        for (Reference* pReference = pCell->m_kPersistentRefs.GetHead(); pReference; pReference = pReference->GetNextInList()) {
            if (ObjectType(pReference->m_pBaseObject) == 'TNOC' && IsEmptyInventory(pReference)
                && pReference->m_pBaseObject->IsRespawn()) {
                pReference->SetEmptyInventory(false);
            }
        }
    }
}

bool NonDynamicData::AddNewObject(BaseObject* pObject) {
    if (!pObject) return false;
    char* pcID = g_kThreadSafeStringBuffer.Get();
    if (strlen(pObject->GetObjectID())) {
        strcpy(pcID, pObject->GetObjectID());
        if (FindObjectByID(pcID)) {
            ReportWarning("AddNewObject can not add object '%s'.\n\nObject's ID is not unique!", pcID);
            return false;
        }
        DebugTrace("AddNewObject() Using new object's ID '%s'.", pcID);
    } else {
        sprintf(pcID, "%d%d%d%d", TES3_Rand(0), TES3_Rand(0), TES3_Rand(0), TES3_Rand(0));
        while (FindObjectByID(pcID)) {
            DebugTrace("Generated ID '%s' is not unique...", pcID);
            sprintf(pcID, "%d%d%d%d", TES3_Rand(0), TES3_Rand(0), TES3_Rand(0), TES3_Rand(0));
        }
        DebugTrace("AddNewObject() Using Generated ID '%s'.", pcID);
        pObject->SetID(pcID);
    }
    pObject->SetObjectModified(true);
    if (pObject->m_kObjectType.Get() == 'LEPS') {
        m_pSpells->PushBack((Reference*)pObject);
    } else {
        m_pObjects->PushBack((Reference*)pObject);
    }
    m_pAllObjectsById->Add(pObject->GetObjectID(), pObject);
    return true;
}

bool NonDynamicData::IsCellNearStartingCell(Cell* pCell) {
    if (!pCell || !g_pWorldController->m_pStartingCell) return false;
    if (g_pWorldController->m_pStartingCell->IsInterior()) {
        return pCell == g_pWorldController->m_pStartingCell ? true : false;
    }
    int iStartX = g_pWorldController->m_pStartingCell->GetExteriorGridX();
    int iStartY = g_pWorldController->m_pStartingCell->GetExteriorGridY();
    int iX = pCell->GetExteriorGridX();
    int iY = pCell->GetExteriorGridY();
    if (abs(iStartX - iX) > 1) return false;
    return abs(iStartY - iY) <= 1 ? true : false;
}

Cell* NonDynamicData::GetOrCreateExteriorCell(NiPoint3 kPosition, bool* pbCreated) {
    *pbCreated = false;
    short sGridX = (int)kPosition.x >> 13;
    short sGridY = (int)kPosition.y >> 13;
    StlList::Node* pNode;
    for (pNode = m_pCells->GetHead(); pNode; pNode = m_pCells->GetNextNode(pNode)) {
        Cell* pCell = (Cell*)pNode->m_pData;
        if (!pCell->IsInterior() && pCell->GetExteriorGridX() == sGridX && pCell->GetExteriorGridY() == sGridY) break;
    }
    if (pNode && pNode->m_pData) return (Cell*)pNode->m_pData;
    Cell* pCell = CreateCell(g_szEmptyString, sGridX, sGridY);
    *pbCreated = true;
    return pCell;
}

void NonDynamicData::ResolveRaceBodyParts() {
    IteratedList::Node* pNode;
    for (pNode = m_pRaces->GetFirst(); pNode; pNode = m_pRaces->GetNext()) {
        ((Race*)pNode->m_pData)->ClearBodyParts();
    }
    for (Object* pObject = (Object*)m_pObjects->GetHead(); pObject; pObject = pObject->GetNextInList()) {
        if (strstr(pObject->GetObjectID(), ".1st")) continue;
        if (pObject->m_kObjectType.Get() != 'YDOB') continue;
        BodyPart* pPart = (BodyPart*)pObject;
        if (pPart->GetDeleted() || pPart->m_cPartType) continue;
        for (pNode = m_pRaces->GetFirst(); pNode; pNode = m_pRaces->GetNext()) {
            Race* pRace = (Race*)pNode->m_pData;
            if (!_stricmp(pRace->m_szID, pPart->GetRaceID())) {
                pRace->SetBodyPart(pPart->m_ucFlags & 1, *(signed char*)&pPart->m_bVampiric, pPart->m_cPart, pPart);
                break;
            }
        }
    }
}
