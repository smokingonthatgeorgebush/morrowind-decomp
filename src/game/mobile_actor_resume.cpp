// MobileActor: the end of a pursuit, and avoiding another actor.
#include <game/mobile.h>
#include <game/reference.h>

static inline void SetState(ActionData& kData, int iState) { kData.m_cAIBehaviorState = iState; }

void MobileActor::StopPursuit() {
    if (m_pPursuit) {
        delete m_pPursuit;
        m_pPursuit = 0;
    }
    MobileActor* pTarget = m_kActionData.m_pTarget;
    if (pTarget) {
        if (IsValidCombatTarget(pTarget, true)) {
            if (GetFlagInCombat()) SetState(m_kActionData, 3);
            if (GetActorBit(20) && GetBaseSlot164()) m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_ALARMED;
        } else if (!GetFlagInCombat()) {
            StartCombat(pTarget);
        } else {
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_ATTACK;
        }
    } else {
        m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    }
}

// Everything is saved unless the actor is already fighting, fleeing or dying;
// the new state is set either way.
static inline void SetBehaviorState(ActionData& kData, int iState) { kData.m_cAIBehaviorState = iState; }

void MobileActor::StartAvoiding(int iUnused) {
    if (!m_cReturnStage && !IsDyingOrDeadAnim()) {
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != AI_BEHAVIOR_PURSUE && iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED && iState != AI_BEHAVIOR_FLEE && iState != AI_BEHAVIOR_FORCED_CAST) {
            m_kActionData.m_kLastPositionBeforeCombat = m_pReference->m_kPosition;
            m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
            m_kActionBeforeCombat = m_kActionData;
        }
    }
    m_sGreetDuration = 0;
    SetBehaviorState(m_kActionData, 4);
    UpdateAvoid();
}
