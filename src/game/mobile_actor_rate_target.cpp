// MobileActor: what an actor would do about another one.
#include <game/data_handler.h>
#include <game/combat_session.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

static inline bool IsPlayer(MobileActor* pActor) { return pActor->m_cActorType == 2; }

// The strongest reaction so far wins, over all actors rated in one scan.
int MobileActor::RateTarget(MobileActor* pActor) {   // 0x00530750
    int iReaction = TARGET_REACTION_NONE;
    if (!pActor || !g_pWorldController->GetMobilePlayer() || pActor->IsDyingOrDeadAnim()) return TARGET_REACTION_NONE;
    if (!IsPlayer(pActor)) {
        Cell* pInterior = g_pDataHandler->m_pCurrentInteriorCell;
        if (pInterior && pInterior != pActor->m_pReference->GetCell()) return TARGET_REACTION_NONE;
    }
    if (GetPointDistance(GetReferencePosition(), pActor->GetReferencePosition()) > 7168.0f) return TARGET_REACTION_NONE;
    float fGreet = 0.0f;
    float fCrime = 0.0f;
    if (IsPlayer(pActor)) {
        if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_GREET && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_HELLO) {
            fGreet = GetGreetRating(pActor);
        }
        if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_ALARMED) fCrime = GetFightBonusForBounty(pActor);
    }
    float fFight = GetActionWeightFight(pActor);
    float fAvoid = GetFightBonusForNearbyFight(pActor);
    if (fGreet < 100.0f) fGreet = 0.0f;
    if (fCrime < 100.0f) fCrime = 0.0f;
    if (fFight < 100.0f) fFight = 0.0f;
    if (fAvoid < 100.0f) fAvoid = 0.0f;
    if (fAvoid != 0.0f && fAvoid >= (float)(unsigned char)m_cNextActionWeight) {
        m_kActionData.m_pTarget = pActor;
        m_cNextActionWeight = (char)fAvoid;
        iReaction = TARGET_REACTION_AVOID;
    }
    if (fGreet != 0.0f && fGreet >= (float)(unsigned char)m_cNextActionWeight) {
        m_kActionData.m_pTarget = pActor;
        m_cNextActionWeight = (char)fGreet;
        iReaction = TARGET_REACTION_GREET;
    }
    if (fFight != 0.0f && fFight >= (float)(unsigned char)m_cNextActionWeight) {
        m_kActionData.m_pTarget = pActor;
        m_cNextActionWeight = (char)fFight;
        iReaction = TARGET_REACTION_FIGHT;
    }
    if (fCrime != 0.0f && fCrime >= (float)(unsigned char)m_cNextActionWeight) {
        m_kActionData.m_pTarget = pActor;
        m_cNextActionWeight = (char)fCrime;
        iReaction = TARGET_REACTION_CRIME;
    }
    if (m_cNextActionWeight && iReaction) {
        MobileActor* pTarget = m_kActionData.m_pTarget;
        if (!pTarget || !IsValidCombatTarget(pTarget, false)
            || !g_pWorldController->m_pMobManager->m_pProcessManager->DetectByActor(this, pTarget)) {
            m_kActionData.m_pTarget = 0;
            iReaction = TARGET_REACTION_NONE;
            m_cNextActionWeight = 0;
        }
    }
    return iReaction;
}
