// ProcessManager's detection and alarm radius checks.
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

float GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70: working name

static inline bool IsDead(MobileActor* pMobile) {
    unsigned char ucState = pMobile->m_kActionData.m_ucAnimStateAttack;
    return ucState == ATTACK_STATE_DEAD || ucState == ATTACK_STATE_DYING;
}

bool ProcessManager::DetectByActor(MobileActor* pActor, MobileActor* pTarget) {
    if (pActor && pActor->IsActiveInline() && pTarget && pTarget->IsActiveInline() && !IsDead(pTarget)) {
        if (!g_pDataHandler->m_pCurrentInteriorCell || pActor->GetCell() == pTarget->GetCell()) {
            pActor->m_uiActorFlags &= ~0x60000000;
            float fTargetHeight = pTarget->m_fHeight;
            float fHeight = pActor->m_fHeight;
            if (CanSee(pActor->GetReferencePosition(), fHeight, pTarget->GetReferencePosition(), fTargetHeight)) {
                return RollDetection(pActor, pTarget, 0);
            }
        }
    }
    return false;
}

void ProcessManager::CheckAlarmRadius(MobileActor* pActor, IteratedList* pResults) {
    if (pActor && pActor->IsActiveInline()) {
        m_kCriticalSection.Enter("ProcessManager::CheckRadius");
        IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
        for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = m_kAIPlanners.GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
            if (pPlanner) {
                MobileActor* pMobile = pPlanner->m_pMobileActor;
                if (pMobile && pMobile->IsActiveInline() && pMobile->m_cActorType != 0 && pMobile != pActor) {
                    float fRadius = g_pWorldController->GetFloatGameSetting(GMST_fAlarmRadius);
                    if (!g_pDataHandler->m_pCurrentInteriorCell || pActor->GetCell() == pMobile->GetCell()) {
                        if (GetDistance(pActor->GetReferencePosition(), pMobile->GetReferencePosition()) <= fRadius) {
                            pResults->AddTail(pPlanner);
                        }
                    }
                }
            }
        }
        m_kAIPlanners.m_pCursor = pCursor;
        m_kCriticalSection.Leave();
    }
}
