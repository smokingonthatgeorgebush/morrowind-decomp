// MobileActor: m_cUnknown224 of an actor's friends.
#include <game/iterated_list.h>
#include <game/mobile_active.h>

int MobileActor::GetFriendsState224() {   // 0x00556de0
    IteratedList* pFriends = GetFriendlyActorList();
    IteratedList::Node* pSavedCursor = pFriends->m_pCursor;
    IteratedList::Node* pNode = pFriends->GetFirst();
    if (pNode) {
        do {
            MobileActor* pFriend = (MobileActor*)pNode->m_pData;
            if (pFriend && pFriend->IsActiveInline()) {
                pFriends->m_pCursor = pSavedCursor;
                return pFriend->m_cUnknown224;
            }
            pNode = pFriends->GetNext();
        } while (pNode);
    }
    pFriends->m_pCursor = pSavedCursor;
    return -1;
}

void MobileActor::SetFriendsState224(int iState) {   // 0x00556e50
    IteratedList* pFriends = GetFriendlyActorList();
    IteratedList::Node* pSavedCursor = pFriends->m_pCursor;
    for (IteratedList::Node* pNode = pFriends->GetFirst(); pNode; pNode = pFriends->GetNext()) {
        MobileActor* pFriend = (MobileActor*)pNode->m_pData;
        if (pFriend && pFriend->IsActiveInline() && pFriend->m_cUnknown224 != 3) pFriend->m_cUnknown224 = iState;
    }
    pFriends->m_pCursor = pSavedCursor;
}
