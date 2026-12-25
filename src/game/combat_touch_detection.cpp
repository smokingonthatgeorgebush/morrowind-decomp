// Combat: finding who a touch spell hits.
#include <float.h>
#include <game/ai_planner.h>
#include <game/combat_session.h>
#include <game/iterated_list.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

static inline bool CanSeeActor(MobileActor* pActor, MobileActor* pTarget) {
    float fTargetHeight = pTarget->m_fHeight;
    float fHeight = pActor->m_fHeight;
    return CanSee(pActor->GetReferencePosition(), fHeight, pTarget->GetReferencePosition(), fTargetHeight);
}

// The closest actor the spell reaches, or 0. As with a weapon, the player can
// hit anyone and aims along the camera; everyone else reaches only their
// targets, on the level, and without a line of sight check.
MobileActor* CombatTouchMagicHitDetection(MobileActor* pActor) {   // 0x00554c30
    MobileActor* pHit = 0;
    if (!pActor) return 0;
    NiNode* pNode = pActor->m_pReference->m_spSceneNode;
    if (!pNode) return 0;
    float fClosest = FLT_MAX;
    // Forwards is the rotation's second column.
    const float* pfRotation = &NODE_TRANSFORM(pNode)->GetLocalRotation().m_pEntry[0][0];
    WorldPoint kDirection;
    kDirection.x = pfRotation[1];
    kDirection.y = pfRotation[4];
    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
    if (pActor == pPlayer) {
        kDirection.z = NODE_TRANSFORM(g_pWorldController->m_kWorldCamera.m_spCameraRoot)->GetLocalRotation().GetEntry(2, 1);
        ProcessManager* pProcessManager = g_pWorldController->m_pMobManager->m_pProcessManager;
        IteratedList* pPlanners = &pProcessManager->m_kAIPlanners;
        if (!pPlanners) return 0;
        pProcessManager->Lock("Combat::WouldHitActor");
        IteratedList::Node* pCursor = pPlanners->m_pCursor;
        for (IteratedList::Node* p = pPlanners->GetFirst(); p; p = pPlanners->GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
            if (pPlanner) {
                MobileActor* pTarget = pPlanner->m_pMobileActor;
                if (pTarget && pActor != pTarget && !pTarget->IsDyingOrDeadAnim() && CanSeeActor(pPlayer, pTarget)
                    && IsCloserTouchHit(pActor, pNode, pTarget, &fClosest, kDirection)) pHit = pTarget;
            }
        }
        pPlanners->m_pCursor = pCursor;
        g_pWorldController->m_pMobManager->m_pProcessManager->Unlock();
    } else {
        kDirection.z = 0.0f;
        IteratedList* pTargets = &pActor->m_kListTargetActors;
        if (!pTargets) return 0;
        IteratedList::Node* pCursor = pTargets->m_pCursor;
        for (IteratedList::Node* p = pTargets->GetFirst(); p; p = pTargets->GetNext()) {
            MobileActor* pTarget = (MobileActor*)p->m_pData;
            if (pTarget && pActor != pTarget && !pTarget->IsDyingOrDeadAnim() && pTarget->IsActiveInline()
                && IsCloserTouchHit(pActor, pNode, pTarget, &fClosest, kDirection)) pHit = pTarget;
        }
        pTargets->m_pCursor = pCursor;
    }
    return pHit;
}
