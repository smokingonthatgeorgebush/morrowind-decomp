// TES3::MobileActor: greeting another actor, and the end of fleeing from one.
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/mobile.h>
#include <game/reference.h>

void MobileActor::StartGreeting(int iUnused) {
    if (IsDyingOrDeadAnim()) {
        m_kActionData.m_pTarget = 0;
        return;
    }
    if (!m_cReturnStage) {
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != AI_BEHAVIOR_PURSUE && iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED && iState != AI_BEHAVIOR_FLEE && iState != AI_BEHAVIOR_FORCED_CAST) {
            m_kActionData.m_kLastPositionBeforeCombat = m_pReference->m_kPosition;
            m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
            m_kActionBeforeCombat = m_kActionData;
        }
    }
    if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
    ClearMovementFlags();
    GetAnimationController()->StopTurning();
    m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_GREET;
}

void MobileActor::StopFleeing(int iFailure) {   // 0x00530390
    if (iFailure > PATH_FAILURE_NONE && iFailure <= PATH_FAILURE_EMPTY && !GetFlagInCombat() && !GetActorBit(20)) {
        m_kActionData.m_pTarget = 0;
        m_cReturnStage = COMBAT_RETURN_START;
    }
    if (m_pPath) {
        delete m_pPath;
        m_pPath = 0;
    }
    MobileActor* pTarget = m_kActionData.m_pTarget;
    if (pTarget) {
        if (IsValidCombatTarget(pTarget, 1)) {
            if (GetFlagInCombat()) m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_ATTACK);
            if (GetActorBit(20) && GetBaseSlot164()) m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_ALARMED);
        } else if (!GetFlagInCombat()) {
            StartCombat(pTarget);
        } else {
            m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_ATTACK);
        }
    } else {
        m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_UNDECIDED);
    }
}
