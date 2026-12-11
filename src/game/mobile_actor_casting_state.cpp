// TES3::MobileActor: what it was doing before and after casting.
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/mobile.h>
#include <game/reference.h>

void MobileActor::SaveStateToCast(int iUnused) {
    if (IsDyingOrDeadAnim()) {
        m_kActionData.m_pTarget = 0;
        return;
    }
    if (!m_cUnknownC0) {
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != 5 && iState != 3 && iState != 9 && iState != 6 && iState != 16) {
            m_kActionData.m_kLastPositionBeforeCombat = m_pReference->m_kPosition;
            m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
            m_kActionBeforeCombat = m_kActionData;
        }
    }
    if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
    ClearMovementFlags();
    GetAnimationController()->StopTurning();
    m_kActionData.m_cAIBehaviorState = 12;
}

// NOT MATCHING YET (0x00530390): the original reads the actor flags again after
// storing the behaviour state; ours reuses the register (208 to 212 bytes
// against 213). Tried early returns, bool locals and swapping the branches.
void MobileActor::ResumeAfterCast(int iType) {
    if (iType > 0 && iType <= 4 && !GetFlagInCombat() && !GetActorBit(20)) {
        m_kActionData.m_pTarget = 0;
        m_cUnknownC0 = 1;
    }
    if (m_pUnknown1BC) {
        delete (AIPath*)m_pUnknown1BC;
        m_pUnknown1BC = 0;
    }
    MobileActor* pTarget = m_kActionData.m_pTarget;
    if (pTarget) {
        if (IsValidCombatTarget(pTarget, 1)) {
            if (GetFlagInCombat()) m_kActionData.m_cAIBehaviorState = 3;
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
