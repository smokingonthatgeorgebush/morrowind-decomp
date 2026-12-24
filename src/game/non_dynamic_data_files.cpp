// TES3::NonDynamicData::DetachSaveGame: letting go of the save game's records.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/region.h>

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    case 2: return pCell->GetTemporaryRefs();
    }
    return 0;
}

void NonDynamicData::DetachSaveGame() {
    if (m_pSaveGameDuringLoadSave && m_bIsSavingOrLoading) {
        Reference* p;
        for (p = m_pObjects->GetHead(); p; p = m_pObjects->GetNext(p)) {
            if (p->GetSourceMod() == m_pSaveGameDuringLoadSave) p->SetSourceMod(0);
        }
        for (p = m_pSpells->GetHead(); p; p = m_pSpells->GetNext(p)) {
            if (p->GetSourceMod() == m_pSaveGameDuringLoadSave) p->SetSourceMod(0);
        }
        IteratedList::Node* pNode;
        for (pNode = m_pRegions->GetFirst(); pNode; pNode = m_pRegions->GetNext()) {
            BaseObject* pObject = (BaseObject*)pNode->m_pData;
            if (pObject->GetSourceMod() == m_pSaveGameDuringLoadSave) pObject->SetSourceMod(0);
        }
        for (pNode = m_pGlobals->GetFirst(); pNode; pNode = m_pGlobals->GetNext()) {
            BaseObject* pObject = (BaseObject*)pNode->m_pData;
            if (pObject->GetSourceMod() == m_pSaveGameDuringLoadSave) pObject->SetSourceMod(0);
        }
        for (StlList::Node* pCellNode = m_pCells->GetHead(); pCellNode; pCellNode = m_pCells->GetNextNode(pCellNode)) {
            Cell* pCell = (Cell*)pCellNode->m_pData;
            if (pCell->GetSourceMod() == m_pSaveGameDuringLoadSave) pCell->SetSourceMod(0);
            for (int i = 0; i < 3; i++) {
                ReferenceList* pList = GetReferenceList(pCell, i);
                if (pList) {
                    for (p = pList->GetHead(); p; p = pList->GetNext(p)) {
                        if (p->GetSourceMod() == m_pSaveGameDuringLoadSave) p->SetSourceMod(0);
                    }
                }
            }
        }
    }
}
