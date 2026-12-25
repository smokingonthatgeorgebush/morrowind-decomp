// TES3::ProcessManager: every actor's head and AI in a frame, and whether
// anyone has noticed the player.
#include <game/ai_planner.h>
#include <game/ai_position.h>
#include <game/animation_data.h>
#include <game/game_setting_ids.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

float GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70: working name

// Actors look at others they can see.
static inline bool CanBeSeen(MobileActor* pMobile) {
    return !pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY]
        && pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON] < 75;
}

static inline bool CanLookAround(MobileActor* pMobile) {
    return !pMobile->IsDyingOrDeadAnim() && pMobile->IsNotKnockedDownOrOut()
        && pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] <= 0;
}

void ProcessManager::Update() {   // 0x0056f4d0
    m_kCriticalSection.Enter("ProcessManager::Update(a)");
    Reference* pPlayerReference = m_pMobilePlayer->m_pReference;
    AnimationData* pPlayerAnimation = pPlayerReference->GetAttachedAnimationData();
    for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = pNode->m_pNext) {
        AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
        MobileActor* pMobile = pPlanner->m_pMobileActor;
        if (!pPlanner || !pMobile || !pMobile->IsActiveInline()) continue;
        Reference* pReference = pMobile->m_pReference;
        AnimationData* pAnimation = pReference->GetAttachedAnimationData();
        if (pPlayerAnimation && !m_pMobilePlayer->IsDyingOrDeadAnim() && m_pMobilePlayer->IsNotKnockedDownOrOut()
            && m_pMobilePlayer->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] <= 0 && CanBeSeen(pMobile)) {
            pPlayerAnimation->HeadTracking(pPlayerReference, pReference);
        }
        if (pAnimation && CanLookAround(pMobile)) {
            MobileActor* pTarget;
            if (pMobile->GetFlagInCombat() && (pTarget = pMobile->m_kActionData.m_pTarget) != 0) {
                if (CanBeSeen(pTarget)) pAnimation->HeadTracking(pReference, pTarget->m_pReference);
            } else {
                if (CanBeSeen(m_pMobilePlayer)) pAnimation->HeadTracking(pReference, pPlayerReference);
                IteratedList::Node* pOther = m_kAIPlanners.GetFirst();
                if (CanBeSeen(pMobile)) {
                    for (; pOther; pOther = pOther->m_pNext) {
                        AIPlanner* pOtherPlanner = (AIPlanner*)pOther->m_pData;
                        if (pOtherPlanner && pOtherPlanner->m_pMobileActor) {
                            Reference* pOtherReference = pOtherPlanner->m_pMobileActor->m_pReference;
                            AnimationData* pOtherAnimation = pOtherReference->GetAttachedAnimationData();
                            if (pOtherAnimation) pOtherAnimation->HeadTracking(pOtherReference, pReference);
                        }
                    }
                }
            }
        }
    }
    m_kCriticalSection.Leave();
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->Simulate();
    m_kCriticalSection.Enter("ProcessManager::UpdateMovement");
    for (int i = 0; i < m_iActivePlannerCount; i++) {
        AIPlanner* pPlanner = m_apActivePlanners[i];
        if (pPlanner && pPlanner->m_pMobileActor && pPlanner->m_pMobileActor->IsActiveInline()) pPlanner->Simulate();
    }
    m_kCriticalSection.Leave();
}

enum PlayerDetection {
    PLAYER_NOT_LOOKED_FOR = -1,
    PLAYER_HIDDEN = 0,
    PLAYER_DETECTED = 1
};

// From MOBILE_FLAG_PLAYER_HIDDEN and MOBILE_FLAG_PLAYER_DETECTED.
static inline short GetPlayerDetection(const MobileActor* pMobile) {
    return ((pMobile->m_uiActorFlags >> 29) & 3) - 1;
}

bool ProcessManager::IsPlayerNoticed(int* piUnaware) {   // 0x0056f8b0
    bool bNoticed = false;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode && !bNoticed; pNode = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
        if (!pPlanner) continue;
        MobileActor* pMobile = pPlanner->m_pMobileActor;
        if (!pMobile || !pMobile->IsActiveInline() || pPlayer->GetFriendlyActorList()->Contains(pMobile)) continue;
        switch (GetPlayerDetection(pMobile)) {
        case PLAYER_HIDDEN:
            if (GetDistance(pMobile->GetReferencePosition(), pPlayer->GetReferencePosition())
                < g_pWorldController->GetFloatGameSetting(GMST_fSneakUseDist)) (*piUnaware)++;
            break;
        case PLAYER_DETECTED:
            bNoticed = true;
            break;
        }
    }
    m_kAIPlanners.m_pCursor = pCursor;
    return bNoticed;
}
