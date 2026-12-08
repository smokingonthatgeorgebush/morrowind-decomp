// ProcessManager's detection and alarm radius checks.
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

float GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70: working name
// Line of sight between two actors' eyes. Working name.
bool CanSee(const NiPoint3* pFrom, float fFromHeight, const NiPoint3* pTo, float fToHeight);   // 0x0053b200

static inline bool IsSimulated(MobileActor* pMobile) {
    bool bActive = (pMobile->m_uiActorFlags >> 2) & 1;
    if (bActive && pMobile->m_pReference) {
        bool bDisabled = (pMobile->m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

static inline bool IsDead(MobileActor* pMobile) {
    unsigned char ucState = pMobile->m_kActionData.m_ucAnimStateAttack;
    return ucState == 0x13 || ucState == 0x12;
}

// NOT MATCHING YET (0x00570960): the inlined activity check spills its bool and
// jumps past the final test (249 bytes against 248).
bool ProcessManager::DetectByActor(MobileActor* pActor, MobileActor* pTarget) {
    if (pActor && IsSimulated(pActor) && pTarget && IsSimulated(pTarget) && !IsDead(pTarget)) {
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

// NOT MATCHING YET (0x005704b0): the same inlined activity check as above (328
// bytes against 324).
void ProcessManager::CheckAlarmRadius(MobileActor* pActor, IteratedList* pResults) {
    if (pActor && IsSimulated(pActor)) {
        m_kCriticalSection.Enter("ProcessManager::CheckRadius");
        IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
        for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = m_kAIPlanners.GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
            if (pPlanner) {
                MobileActor* pMobile = pPlanner->m_pMobileActor;
                if (pMobile && IsSimulated(pMobile) && pMobile->m_cActorType != 0 && pMobile != pActor) {
                    float fRadius = g_pWorldController->GetFloatGameSetting(0x492);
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
