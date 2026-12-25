// MobileActor: friends joining a fight.
#include <game/item_data.h>
#include <game/mobile_active.h>
#include <game/script.h>

// A script with a short OnPCHitMe is told of a hit by the player, and decides
// for itself what that means.
static inline void AlertAllies(IteratedList* pAllies, MobileActor* pEnemy) {
    for (IteratedList::Node* pNode = pAllies->GetFirst(); pNode; pNode = pAllies->GetNext()) {
        MobileActor* pAlly = (MobileActor*)pNode->m_pData;
        if (!pAlly || !pAlly->IsActiveInline()) continue;
        ItemData* pData = pAlly->m_pReference->GetAttachedItemData();
        int iIndex;
        if (pEnemy->m_cActorType == ACTOR_TYPE_PLAYER && pData && pData->m_pScript
            && ((Script*)pData->m_pScript)->GetLocalVarIndexAndType("OnPCHitMe", &iIndex) == 's') {
            pData->m_pVariables->m_psShortValues[iIndex] = 1;
            continue;
        }
        pAlly->GetTargetActorList()->AddList(pEnemy->GetFriendlyActorList());
        pAlly->StartCombat(pEnemy);
    }
}

// Original bug: the cursor of the first list is put back into the second.
void MobileActor::AlertAlliesAgainst(MobileActor* pFirst, MobileActor* pSecond) {   // 0x00556320
    if (!pFirst || !pSecond) return;
    IteratedList* pAllies = pFirst->GetFriendlyActorList();
    if (pAllies->Contains(pSecond)) pFirst->ResetFriendlyActors();
    IteratedList::Node* pCursor = pAllies->m_pCursor;
    AlertAllies(pAllies, pSecond);
    pAllies = pSecond->GetFriendlyActorList();
    if (pAllies->Contains(pFirst)) pSecond->ResetFriendlyActors();
    AlertAllies(pAllies, pFirst);
    pAllies->m_pCursor = pCursor;
}
