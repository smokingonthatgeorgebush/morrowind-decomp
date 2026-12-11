// TES3::MobileActor: taking sides.
#include <game/mobile.h>
#include <game/world_controller.h>

void MobileActor::AddFriendlyActor(MobileActor* pFriend) {
    if (!pFriend) return;
    IteratedList* pList = &m_kListFriendlyActors;
    if (!pList) return;
    if (pList->Contains(g_pWorldController->GetMobilePlayer())) pFriend->ResetCombatState();
    IteratedList::Node* pCursor = pList->m_pCursor;
    for (IteratedList::Node* p = pList->GetFirst(); p; p = pList->GetNext()) {
        MobileActor* pOther = (MobileActor*)p->m_pData;
        if (pOther) {
            pOther->m_kListFriendlyActors.AddUnique(pFriend);
            pFriend->m_kListFriendlyActors.AddUnique(pOther);
            IteratedList* pTargets = &pOther->m_kListTargetActors;
            if (pTargets->Contains(pFriend)) {
                pTargets->RemoveData(pFriend);
                if (pOther->m_kActionData.m_pTarget == pFriend) pOther->m_kActionData.SetTarget(0, 0);
            }
            pTargets = &pFriend->m_kListTargetActors;
            if (pTargets->Contains(pOther)) {
                pTargets->RemoveData(pOther);
                if (pFriend->m_kActionData.m_pTarget == pOther) pFriend->m_kActionData.SetTarget(0, 0);
            }
        }
    }
    pList->m_pCursor = pCursor;
    pFriend->m_kListTargetActors.AddList(&m_kListTargetActors);
}
