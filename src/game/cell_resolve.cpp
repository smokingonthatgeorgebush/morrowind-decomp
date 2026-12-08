// Resolving a cell's references after loading, and finding its north marker.
#include <game/cell.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/static.h>

void Cell::ResolveReferences(NonDynamicData* pData) {
    ResolveCell004dc610();
    ReferenceList* pList = &m_kPersistentRefs;
    if (pList) {
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
            pReference->ResolveInternalIDs(pData);
        }
    }
    pList = &m_kActors;
    if (pList) {
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
            pReference->ResolveInternalIDs(pData);
        }
    }
    if (g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters
        && !g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
        SetObjectModified(false);
        if (m_pMovedReferences) {
            for (IteratedList::Node* pNode = m_pMovedReferences->GetFirst(); pNode; pNode = m_pMovedReferences->GetFirst()) {
                CellMovedReference* pMoved = (CellMovedReference*)pNode->m_pData;
                if (pMoved) delete pMoved;
                m_pMovedReferences->RemoveNode(pNode);
            }
            delete m_pMovedReferences;
            m_pMovedReferences = 0;
        }
    }
}

static inline Reference* FindReferenceOf(ReferenceList* pList, BaseObject* pObject) {
    if (pList && pObject) {
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
            PhysicalObject* pBase = pReference->m_pBaseObject;
            if (pBase && !pReference->GetDeleted()) {
                if (pBase == pObject) return pReference;
                if (pBase->IsActorInstance() && ((Actor*)pBase)->GetBaseActor() == pObject) return pReference;
            }
        }
    }
    return 0;
}

Reference* Cell::GetNorthMarker() {
    for (int i = 0; i < 2; i++) {
        Reference* pReference = 0;
        switch (i) {
        case 0:
            pReference = FindReferenceOf(&m_kPersistentRefs, g_pNorthMarker);
            break;
        case 1:
            pReference = FindReferenceOf(&m_kTemporaryRefs, g_pNorthMarker);
            break;
        }
        if (pReference) return pReference;
    }
    return 0;
}

// NOT MATCHING YET (0x004dbd60): Cell::FindReferenceOfObject searches the
// actor list for actors, else the persistent then temporary lists, with
// FindReferenceOf and a skip-deleted argument. The loops match; the switch's
// exits are laid out 2 to 8 bytes longer than the original in every shape tried.
