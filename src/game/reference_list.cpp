// TES3::ReferenceList: the intrusive list of references a cell keeps (and the
// list of every loaded object, which NonDynamicData links the same way).
//
// Built without /Ob2 (units.json): PushBack calls InsertAfter instead of
// inlining it, which only plain /O2 reproduces.
#include <game/cell.h>
#include <game/reference.h>

void ReferenceList::Remove(Reference* pReference) {
    if (pReference == m_pHead) m_pHead = (Reference*)m_pHead->m_pNextInCollection;
    if (pReference == m_pTail) m_pTail = (Reference*)m_pTail->m_pPreviousInCollection;
    if (pReference->m_pPreviousInCollection) {
        pReference->m_pPreviousInCollection->m_pNextInCollection = pReference->m_pNextInCollection;
    }
    if (pReference->m_pNextInCollection) {
        pReference->m_pNextInCollection->m_pPreviousInCollection = pReference->m_pPreviousInCollection;
    }
    pReference->m_pOwningCollection = 0;
    m_iCount--;
}

Reference* ReferenceList::InsertAfter(Reference* pAfter, Reference* pReference) {
    pReference->m_pPreviousInCollection = pAfter;
    if (pAfter) {
        pReference->m_pNextInCollection = pAfter->m_pNextInCollection;
        if (pAfter->m_pNextInCollection) pAfter->m_pNextInCollection->m_pPreviousInCollection = pReference;
        pAfter->m_pNextInCollection = pReference;
    } else {
        pReference->m_pNextInCollection = 0;
    }
    if (!pReference->m_pNextInCollection) m_pTail = pReference;
    if (!pReference->m_pPreviousInCollection) m_pHead = pReference;
    m_iCount++;
    pReference->m_pOwningCollection = this;
    return pReference;
}

Reference* ReferenceList::PushBack(Reference* pReference) {
    return InsertAfter(m_pTail, pReference);
}

// Deletes every reference, last first.
void ReferenceList::Clear() {
    while (m_pTail) {
        Reference* pPrevious = (Reference*)m_pTail->m_pPreviousInCollection;
        delete m_pTail;
        m_pTail = pPrevious;
    }
    m_iCount = 0;
    m_pHead = 0;
    m_pTail = 0;
}

Reference* ReferenceList::GetNext(Reference* pReference) {
    return (Reference*)pReference->m_pNextInCollection;
}

Reference* ReferenceList::GetHead() {
    return m_pHead;
}
