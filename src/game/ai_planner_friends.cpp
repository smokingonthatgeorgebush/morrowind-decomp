// The friends of an actor whose AI package changed.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/iterated_list.h>
#include <game/mobile.h>

// AIPlanner::GetActivePackage, inlined.
static inline AIPackage* FindActivePackage(AIPlanner* pPlanner) {
    if (pPlanner->m_iNextOpenPackageIndex && pPlanner->m_iCurrentPackageIndex != -1) {
        return pPlanner->m_apPackages[pPlanner->m_iCurrentPackageIndex];
    }
    return 0;
}

// NOT MATCHING YET (0x005648e0): 2 bytes differ: the first look for the active
// package loads it into ecx, ours into edx. Tried the look as a member, with a
// bool result, in one variable for both looks, the loop body in helpers, and
// the switch as ifs.
// The former friends forget each other first. Then whoever escorts or follows
// someone makes friends with it again, and so do all of that one's friends.
void ShareFriends(MobileActor* pActor) {   // 0x005648e0
    if (!pActor) return;
    IteratedList* pFriends = pActor->GetFriendlyActorList();
    if (!pFriends) return;
    IteratedList* pCopy = new IteratedList;
    IteratedList::Node* p;
    for (p = pFriends->GetFirst(); p; p = pFriends->GetNext()) pCopy->AddTail(p->m_pData);
    for (p = pCopy->GetFirst(); p; p = pCopy->GetNext()) {
        MobileActor* pFriend = (MobileActor*)p->m_pData;
        pFriend->GetFriendlyActorList()->RemoveAll();
        pFriend->GetFriendlyActorList()->AddTail(pFriend);
    }
    for (p = pCopy->GetFirst(); p; p = pCopy->GetNext()) {
        MobileActor* pFriend = (MobileActor*)p->m_pData;
        if (!pFriend->m_pAIPlanner || !FindActivePackage(pFriend->m_pAIPlanner)) continue;
        AIPackage* pPackage = FindActivePackage(pFriend->m_pAIPlanner);
        MobileActor* pTarget;
        switch (pPackage->m_iPackageType) {
        case AI_PACKAGE_ESCORT:
            pTarget = pPackage->m_pTargetActor;
            if (!pTarget) continue;
            pPackage->SetTargetActorAsFriend(pTarget);
            break;
        case AI_PACKAGE_FOLLOW:
            pTarget = pPackage->m_pTargetActor;
            if (!pTarget) continue;
            pPackage->SetTargetActorAsFriendIfActive(pTarget);
            break;
        default:
            continue;
        }
        IteratedList* pList = pFriend->GetFriendlyActorList();
        for (IteratedList::Node* q = pList->GetFirst(); q; q = pList->GetNext()) {
            MobileActor* pOther = (MobileActor*)q->m_pData;
            if (pOther->GetFriendlyActorList() && pOther->GetFriendlyActorList()->GetCount() != pList->GetCount()) {
                pOther->AddFriendlyActor(pTarget);
            }
        }
    }
    pCopy->RemoveAll();
    delete pCopy;
}
