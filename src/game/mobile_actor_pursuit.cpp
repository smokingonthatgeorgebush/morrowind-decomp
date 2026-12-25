// MobileActor: following another actor over a distance.
#include <game/ai_behavior.h>
#include <game/mobile_active.h>

// Keeps what the actor was doing, unless it is already fighting, fleeing or
// pursuing. Then it follows the target, or goes back to fighting if it can't:
// the target is gone, invisible, or has a chameleon effect of 75 or more.
void MobileActor::StartPursuit(MobileActor* pTarget, bool bFindPath) {   // 0x0052fa00
    if (!m_cReturnStage && !IsDyingOrDeadAnim()) {
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != AI_BEHAVIOR_PURSUE && iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED
            && iState != AI_BEHAVIOR_FLEE && iState != AI_BEHAVIOR_FORCED_CAST) {
            Reference* pReference = m_pReference;
            m_kActionData.m_kLastPositionBeforeCombat = pReference->m_kPosition;
            m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
            m_kActionBeforeCombat = m_kActionData;
        }
    }
    if (pTarget && pTarget->IsActiveInline() && !pTarget->IsDyingOrDeadAnim()
        && !pTarget->m_aiEffectAttributes[23] && pTarget->m_aiEffectAttributes[11] < 75) {
        if (bFindPath) StartPathToActor(pTarget);
        if (m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE && bFindPath) return;
        if (!m_pPursuit) m_pPursuit = new PursuitData(this, pTarget, false, 200.0f);
        if (m_pPursuit && !m_pPursuit->m_bFinished) {
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_PURSUE;
            return;
        }
    }
    StopPursuit();
}
