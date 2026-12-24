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

static inline Reference* FindReferenceOf(ReferenceList* pList, BaseObject* pObject, bool bSkipDeleted) {
    if (pList && pObject) {
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
            PhysicalObject* pBase = pReference->m_pBaseObject;
            if (pBase && (!bSkipDeleted || !pReference->GetDeleted())) {
                if (pBase == pObject) return pReference;
                if (pBase->IsActorInstance() && ((Actor*)pBase)->GetBaseActor() == pObject) return pReference;
            }
        }
    }
    return 0;
}

static inline Reference* FindReferenceOfType(ReferenceList* pList, int iType, bool bSkipDeleted) {
    if (!pList) return 0;
    for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
        if (pReference->m_pBaseObject->m_kObjectType.Get() == iType && (!bSkipDeleted || !pReference->GetDeleted())) {
            return pReference;
        }
    }
    return 0;
}

Reference* Cell::GetNorthMarker() {
    for (int i = 0; i < 2; i++) {
        Reference* pReference = 0;
        switch (i) {
        case 0:
            pReference = FindReferenceOf(&m_kPersistentRefs, g_pNorthMarker, true);
            break;
        case 1:
            pReference = FindReferenceOf(&m_kTemporaryRefs, g_pNorthMarker, true);
            break;
        }
        if (pReference) return pReference;
    }
    return 0;
}

// The first reference to an object, or to an instance of it: among the actors
// for an actor, else among the persistent and then the temporary references.
Reference* Cell::FindReferenceOfObject(BaseObject* pObject, bool bSkipDeleted) {
    Reference* pReference = 0;
    if (pObject) {
        switch (pObject->m_kObjectType.Get()) {
        case 'AERC':
        case 'CERC':
        case 'CCPN':
        case '_CPN':
            return FindReferenceOf(&m_kActors, pObject, bSkipDeleted);
        default:
            pReference = FindReferenceOf(&m_kPersistentRefs, pObject, bSkipDeleted);
            if (!pReference) return FindReferenceOf(&m_kTemporaryRefs, pObject, bSkipDeleted);
            break;
        }
    }
    return pReference;
}

Reference* Cell::FindReferenceOfID(const char* pcID, bool bSkipDeleted) {
    BaseObject* pObject = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcID);
    if (!pObject) return 0;
    return FindReferenceOfObject(pObject, bSkipDeleted);
}

// Only NPCs and creatures are looked for among the actors.
Reference* Cell::GetFirstReferenceOfType(int iType, bool bSkipDeleted) {
    Reference* pReference;
    if (iType == '_CPN' || iType == 'AERC') {
        pReference = FindReferenceOfType(&m_kActors, iType, bSkipDeleted);
        if (pReference) return pReference;
    } else {
        pReference = FindReferenceOfType(&m_kPersistentRefs, iType, bSkipDeleted);
        if (pReference) return pReference;
        pReference = FindReferenceOfType(&m_kTemporaryRefs, iType, bSkipDeleted);
        if (pReference) return pReference;
    }
    return pReference;
}
