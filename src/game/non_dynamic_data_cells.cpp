// NonDynamicData: searching the loaded cells and game files.
#include <stdio.h>
#include <game/cell.h>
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
