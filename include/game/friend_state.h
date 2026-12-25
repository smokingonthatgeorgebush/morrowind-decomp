// The +0x224 state that friends share, as inlined by the combat code.
#ifndef GAME_FRIEND_STATE_H
#define GAME_FRIEND_STATE_H

#include <game/iterated_list.h>
#include <game/mobile_active.h>

// The +0x224 state of the first actor in the list that is in the simulation
// and not disabled, or -1; the list's cursor is left where it was.
static inline int GetFirstActiveState(IteratedList* pList) {
    IteratedList::Node* pSavedCursor = pList->m_pCursor;
    IteratedList::Node* pNode = pList->GetFirst();
    if (pNode) {
        do {
            MobileActor* pActor = (MobileActor*)pNode->m_pData;
            if (pActor && pActor->IsActiveInline()) {
                pList->m_pCursor = pSavedCursor;
                return pActor->m_cUnknown224;
            }
            pNode = pList->GetNext();
        } while (pNode);
    }
    pList->m_pCursor = pSavedCursor;
    return -1;
}

// Sets it for every actor in the list that is in the simulation and not
// disabled, except where it is 3.
static inline void SetActiveStates(IteratedList* pList, int iState) {
    IteratedList::Node* pSavedCursor = pList->m_pCursor;
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
        MobileActor* pActor = (MobileActor*)pNode->m_pData;
        if (pActor && pActor->IsActiveInline() && pActor->m_cUnknown224 != 3) pActor->m_cUnknown224 = iState;
    }
    pList->m_pCursor = pSavedCursor;
}

#endif // GAME_FRIEND_STATE_H
