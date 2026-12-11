// TES3::MobileActor: ending every fight with the player.
#include <game/mobile.h>
#include <game/world_controller.h>

void MobileActor::EndCombatWithPlayer() {
    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
    if (pPlayer) {
        pPlayer->StopAlliesFighting();
        pPlayer->m_uiActorFlags &= ~0x100000;
        IteratedList* pList = pPlayer->GetFriendlyActorList();
        IteratedList::Node* pCursor = pList->m_pCursor;
        for (IteratedList::Node* p = pList->GetFirst(); p; p = pList->GetNext()) {
            MobileActor* pFriend = (MobileActor*)p->m_pData;
            if (pFriend) {
                pFriend->ResetCombatState();
                pFriend->GetTargetActorList()->RemoveAll();
            }
        }
        pList->m_pCursor = pCursor;
    }
    IteratedList* pAll = g_pWorldController->m_pAllMobileActors;
    for (IteratedList::Node* p = pAll->GetFirst(); p; p = pAll->GetNext()) {
        MobileActor* pActor = (MobileActor*)p->m_pData;
        if (pActor->m_pReference && (pActor->GetActorBit(20) || pActor->m_kActionData.m_sFightAttrCombatChange)) {
            pActor->StopAlliesFighting();
            pActor->GetTargetActorList()->RemoveAll();
            pActor->ResetCombatState();
        }
    }
}
