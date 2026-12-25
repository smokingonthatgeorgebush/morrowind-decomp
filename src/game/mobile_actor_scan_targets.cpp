// MobileActor: looking around for someone to greet, fight, chase or avoid.
#include <game/actor_animation_controller.h>
#include <game/ai_planner.h>
#include <game/friend_state.h>
#include <game/game_setting_ids.h>
#include <game/mob_manager.h>
#include <game/world_controller.h>

static inline ProcessManager* GetProcessManager() { return g_pWorldController->m_pMobManager->m_pProcessManager; }

static inline void SetFlags(unsigned int& uiFlags, unsigned int uiMask) { uiFlags |= uiMask; }

// Rates the player and every actor with AI, then acts on the strongest
// reaction.
void MobileActor::ScanForTargets() {   // 0x00558bc0
    if (IsDyingOrDeadAnim() || !IsNotKnockedDownOrOut() || m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] > 0) return;
    ProcessManager* pProcessManager = GetProcessManager();
    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
    if (pProcessManager->IsWithinRange(this, pPlayer, 2000.0f)) pProcessManager->DetectByActor(this, pPlayer);
    // Someone it is already dealing with keeps its attention.
    MobileActor* pOldTarget = m_kActionData.m_pTarget;
    if (pOldTarget) {
        if (!pOldTarget->IsActiveInline() || pOldTarget->IsDyingOrDeadAnim()) m_kActionData.SetTarget(0, 0);
        int iBehavior = m_kActionData.m_cAIBehaviorState;
        if (iBehavior == AI_BEHAVIOR_ATTACK) {
            if (GetActorBit(16)) return;
        } else if (iBehavior == AI_BEHAVIOR_ALARMED) {
            if (GetActorBit(20)) return;
        } else if (iBehavior == AI_BEHAVIOR_FLEE || iBehavior == AI_BEHAVIOR_PURSUE || iBehavior == AI_BEHAVIOR_FORCED_CAST) {
            return;
        }
    }
    m_cNextActionWeight = 0;
    int iReaction = TARGET_REACTION_NONE;
    int iNewReaction = TARGET_REACTION_NONE;
    if (pPlayer && pPlayer->IsActiveInline() && !GetFriendlyActorList()->Contains(pPlayer)) iReaction = RateTarget(pPlayer);
    IteratedList* pPlanners = &GetProcessManager()->m_kAIPlanners;
    if (!pPlanners) return;
    GetProcessManager()->Lock("Actor::ScanForTargets");
    IteratedList::Node* pSavedCursor = pPlanners->m_pCursor;
    for (IteratedList::Node* p = pPlanners->GetFirst(); p; p = pPlanners->GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (!pPlanner) continue;
        MobileActor* pActor = pPlanner->m_pMobileActor;
        if (pActor && pActor != this && pActor->IsActiveInline() && !GetFriendlyActorList()->Contains(pActor)) {
            iNewReaction = RateTarget(pActor);
        }
        if (iNewReaction) iReaction = iNewReaction;
    }
    pPlanners->m_pCursor = pSavedCursor;
    GetProcessManager()->Unlock();
    if (!iReaction) {
        m_kActionData.SetTarget(0, 0);
    } else {
        GetAnimationController()->StopTurning();
        m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
        m_cReturnStage = COMBAT_RETURN_NONE;
    }
    MobileActor* pTarget = m_kActionData.m_pTarget;
    if (!pTarget) return;
    switch (iReaction) {
    case TARGET_REACTION_FIGHT:
        if (pTarget != pPlayer && !pPlayer->GetFriendlyActorList()->Contains(pTarget)) {
            AlertAlliesAgainst(this, pTarget);
            return;
        }
        if (GetFirstActiveState(GetFriendlyActorList()) != 2) {
            int iState = GetFirstActiveState(pPlayer->GetFriendlyActorList());
            if (iState == -1 || iState == 0) {
                SetActiveStates(pTarget->GetFriendlyActorList(), 0);
                SetActiveStates(GetFriendlyActorList(), 1);
                SetFlags(pTarget->m_uiActorFlags, 0x20000);
            }
        } else {
            SetActiveStates(pTarget->GetFriendlyActorList(), 1);
        }
        StartCombat(pTarget);
        break;
    case TARGET_REACTION_GREET:
        StartGreeting((int)pTarget);
        break;
    case TARGET_REACTION_AVOID:
        StartAvoiding((int)pTarget);
        break;
    case TARGET_REACTION_CRIME: {
        int iBountyLimit = g_pWorldController->GetGameSettingValue(GMST_iCrimeThreshold)
                         * g_pWorldController->GetGameSettingValue(GMST_iCrimeThresholdMultiplier);
        RespondToCrime(pTarget, iBountyLimit, false);
        break;
    }
    }
}
