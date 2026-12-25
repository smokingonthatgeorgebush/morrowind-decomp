// MobileActor: going back to where it was before a fight.
#include <float.h>
#include <game/action_data_copy.h>
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/mobile_active.h>
#include <game/path_search.h>

static inline void StandStill(MobileActor* pActor) {
    if (!pActor->GetActorBit(9)) pActor->SetInstantVelocity(NiPoint3::ZERO);
}

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return kFirst.x == kSecond.x && kFirst.y == kSecond.y && kFirst.z == kSecond.z;
}

static inline void SetTarget(ActionData& kData, MobileActor* pTarget) { kData.m_pTarget = pTarget; }
static inline void SetAnimState(ActionData& kData, int iState) { kData.m_ucAnimStateAttack = iState; }
static inline void SetBehavior(ActionData& kData, int iState) { kData.m_cAIBehaviorState = iState; }
static inline void SetReturnStage(MobileActor* pActor, int iStage) { pActor->m_cReturnStage = iStage; }

static inline void RestoreData(ActionData& kData, const ActionData& kBefore) {
    kData = kBefore;
    kData.m_pTarget = 0;
}

// Picks up what the actor was doing before the fight, for its AI package...
static inline void RestoreAction(MobileActor* pActor) {
    RestoreData(pActor->m_kActionData, pActor->m_kActionBeforeCombat);
    pActor->m_cReturnStage = COMBAT_RETURN_NONE;
}

// ...and once it is back.
static inline void FinishReturn(MobileActor* pActor) {
    pActor->m_kActionData = pActor->m_kActionBeforeCombat;
    SetTarget(pActor->m_kActionData, 0);
    SetReturnStage(pActor, COMBAT_RETURN_NONE);
}

// Does one step, and moves on to the next stage when that is done. An actor
// with an AI package goes back to that instead, wherever it is.
void MobileActor::ReturnFromCombat() {   // 0x0052f010
    switch (m_cReturnStage) {
    case COMBAT_RETURN_START: {
        unsigned char ucAnimState = m_kActionData.m_ucAnimStateAttack;
        if (ucAnimState == ATTACK_STATE_UNREADYING_WEAPON || ucAnimState == ATTACK_STATE_UNREADYING_MAGIC || ucAnimState == ATTACK_STATE_READY) return;
        GetAnimationController()->StopTurning();
        SetAnimState(m_kActionData, ATTACK_STATE_IDLE);
        SetBehavior(m_kActionData, AI_BEHAVIOR_UNDECIDED);
        m_cPrevAIBehaviourState = AI_BEHAVIOR_UNDECIDED;
        StandStill(this);
        ClearMovementFlags();
        AIPackage* pPackage = m_pAIPlanner->GetActivePackage();
        if (pPackage) {
            switch (pPackage->m_iPackageType) {
            case AI_PACKAGE_FOLLOW:
                ((AIPackageFollow*)pPackage)->m_kPoints.clear();
                m_cReturnStage = COMBAT_RETURN_NONE;
                return;
            case AI_PACKAGE_ESCORT:
                RestoreAction(this);
                return;
            case AI_PACKAGE_WANDER:
                if ((float)(unsigned int)pPackage->m_iDistance <= 1.0f) break;   // stands guard
                if (((AIPackageWander*)pPackage)->m_pPath) ((AIPackageWander*)pPackage)->m_pPath->m_kPoints.clear();
                // falls through
            case AI_PACKAGE_TRAVEL:
                RestoreAction(this);
                return;
            }
        }
        NiPoint3& kPosition = m_kActionBeforeCombat.m_kLastPositionBeforeCombat;
        if (IsSamePoint(kPosition, NiPoint3::ZERO) || kPosition.x == FLT_MAX) kPosition = m_kActionData.m_kHomePosition;
        if (m_pActorAnimationController->TurnToward(GetReferencePosition(), &kPosition, false)) {
            StandStill(this);
            SetBehavior(m_kActionData, AI_BEHAVIOR_UNDECIDED);
            m_cReturnStage = COMBAT_RETURN_FACE;
        } else {
            m_cReturnStage = COMBAT_RETURN_TURN;
        }
        break;
    }
    case COMBAT_RETURN_TURN:
        StandStill(this);
        SetBehavior(m_kActionData, AI_BEHAVIOR_UNDECIDED);
        if (TurnTowards(&m_kActionBeforeCombat.m_kLastPositionBeforeCombat, 15.0f, false)) m_cReturnStage = COMBAT_RETURN_WALK;
        break;
    case COMBAT_RETURN_WALK: {
        NiPoint3& kDestination = m_kActionData.m_kWalkDestination;
        if (!IsSamePoint(kDestination, m_kActionBeforeCombat.m_kLastPositionBeforeCombat)) kDestination = m_kActionBeforeCombat.m_kLastPositionBeforeCombat;
        if (m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE) return;
        if (!m_pActorAnimationController->TurnToward(GetReferencePosition(), &kDestination, false) && !WalkTo(&kDestination)) {
            m_usMovementFlags = (m_usMovementFlags & ~0x200) | 0x101;
            TurnToFace(&kDestination);
            return;
        }
        if (m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE) return;
        StandStill(this);
        SetBehavior(m_kActionData, AI_BEHAVIOR_UNDECIDED);
        m_cReturnStage = COMBAT_RETURN_FACE;
    }
        // falls through
    case COMBAT_RETURN_FACE:
        StandStill(this);
        SetBehavior(m_kActionData, AI_BEHAVIOR_UNDECIDED);
        if (TurnToFacing(m_kActionBeforeCombat.m_sRescaledFacingBeforeCombat * (1.0f / 5119.0f))) {
            FinishReturn(this);
        }
        break;
    }
}
