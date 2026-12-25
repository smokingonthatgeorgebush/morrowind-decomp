// TES3::MobileActor: starting a fight.
#include <game/actor_animation_controller.h>
#include <game/combat_session.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/point_argument.h>
#include <game/reference.h>

// A dead or dying actor only forgets the target. Otherwise the actor saves
// what it was doing (unless it was already fighting), adds the target to its
// list and, unless it is the player outside combat, gets a combat session, a
// battle cry and a turn towards the target it can see.
void MobileActor::StartCombat(MobileActor* pTarget) {   // 0x00530470
    if (IsDyingOrDeadAnim()) {
        if (m_kActionData.m_pTarget != pTarget) return;
        m_kActionData.m_pTarget = 0;
        return;
    }
    bool bPlayerAtPeace = false;
    if (m_cActorType == 2 && !GetActorBit(15)) {
        bPlayerAtPeace = true;
    } else {
        if (!m_cReturnStage) {
            int iState = m_kActionData.m_cAIBehaviorState;
            if (iState != AI_BEHAVIOR_PURSUE && iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED && iState != AI_BEHAVIOR_FLEE && iState != AI_BEHAVIOR_FORCED_CAST) {
                CopyPoint(&m_kActionData.m_kLastPositionBeforeCombat, &m_pReference->m_kPosition);
                m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
                m_kActionBeforeCombat = m_kActionData;
            }
        }
        m_cReturnStage = COMBAT_RETURN_NONE;
        m_sGreetDuration = 0;
    }
    if (!pTarget || pTarget->IsDyingOrDeadAnim()) {
        if (!bPlayerAtPeace) m_cReturnStage = COMBAT_RETURN_START;
        return;
    }
    if (GetAnimationController()) GetAnimationController()->StopTurning();
    if (!bPlayerAtPeace && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_ATTACK) m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_ATTACK;
    if (GetTargetActorList()->Contains(pTarget) && GetFlagInCombat()) return;
    m_uiActorFlags |= 0x10000;
    GetTargetActorList()->AddUnique(pTarget);
    if (bPlayerAtPeace) return;
    if (GetAnimationController()) GetAnimationController()->StopTurning();
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_WAIT) m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
    if (!m_pCombatSession) m_pCombatSession = new CombatSession(this);
    ApplyEquippedConstantEffectEnchantments();
    if (m_cActorType == 1) PlayVoiceover(5);
    if (!m_kActionData.m_pTarget) m_kActionData.m_pTarget = pTarget;
    MobileActor* pCurrent = m_kActionData.m_pTarget;
    if (pCurrent) {
        NiPoint3 kTargetPosition = *pCurrent->GetReferencePosition();
        float fTargetHeight = pCurrent->m_fHeight;
        float fHeight = m_fHeight;
        if (CanSee(GetReferencePosition(), fHeight, &kTargetPosition, fTargetHeight)) {
            m_kTurnTarget = kTargetPosition;
            TurnTowards(&m_kTurnTarget, 15.0f, false);
        }
    } else {
        m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    }
}
