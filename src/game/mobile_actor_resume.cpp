// MobileActor: going into and back into combat.
#include <game/mobile.h>
#include <game/reference.h>

static inline void SetState(ActionData& kData, int iState) { kData.m_cAIBehaviorState = iState; }

void MobileActor::ResumeCombat() {
    if (m_pPursuit) {
        delete m_pPursuit;
        m_pPursuit = 0;
    }
    MobileActor* pTarget = m_kActionData.m_pTarget;
    if (pTarget) {
        if (IsValidCombatTarget(pTarget, 1)) {
            if (GetFlagInCombat()) SetState(m_kActionData, 3);
            if (GetActorBit(20) && GetBaseSlot164()) m_kActionData.m_cAIBehaviorState = 9;
        } else if (!GetFlagInCombat()) {
            StartCombat(pTarget);
        } else {
            m_kActionData.m_cAIBehaviorState = 3;
        }
    } else {
        m_kActionData.m_cAIBehaviorState = -1;
    }
}

// Everything is saved unless the actor is already fighting, fleeing or dying;
// the new state is set either way.
static inline void SetBehaviorState(ActionData& kData, int iState) { kData.m_cAIBehaviorState = iState; }

void MobileActor::SaveStateBeforeCombat(int iUnused) {
    if (!m_cUnknownC0 && !IsDyingOrDeadAnim()) {
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != 5 && iState != 3 && iState != 9 && iState != 6 && iState != 16) {
            m_kActionData.m_kLastPositionBeforeCombat = m_pReference->m_kPosition;
            m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
            m_kActionBeforeCombat = m_kActionData;
        }
    }
    m_sGreetDuration = 0;
    SetBehaviorState(m_kActionData, 4);
    FUN_00531f20();
}
