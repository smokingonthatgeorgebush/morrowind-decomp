// TES3::ProcessManager: every actor's AI and movement in a frame.
#include <game/mobile_active.h>
#include <game/periodic_timers.h>
#include <game/process_manager_planners.h>

// NOT MATCHING YET (0x0056f250): 480 bytes against 489. The original keeps the
// queue's first node in ebx, and so has to put the index on the stack while a
// planner is deleted; ours keeps the index in a register. Tried the removal from
// the array in helpers, and the index stepped back before and after.
// Lets every active actor act, then moves it; corpses move even out of the
// simulation. A planner nobody uses any more is deleted.
void ProcessManager::CalculateMovement(float fDeltaTime) {   // 0x0056f250
    m_bThreeSecondsPassed = g_kPeriodicTimers.Advance(g_kPeriodicTimers.m_kThreeSeconds);
    m_kCriticalSection.Enter("ProcessManager::CalculateMovement");
    for (int i = 0; i < m_iActivePlannerCount; i++) {
        AIPlanner* pPlanner = m_apActivePlanners[i];
        if (!pPlanner) continue;
        if (pPlanner->m_pMobileActor && pPlanner->m_pMobileActor->IsActiveInline()) pPlanner->ResetMovement();
        MobileActor* pMobile = pPlanner->m_pMobileActor;
        if (pMobile && (pMobile->IsActiveInline() || pMobile->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD)) {
            pPlanner->ProcessMovement(fDeltaTime);
        }
        if (!pPlanner->m_iRefCount) {
            m_iActivePlannerCount--;
            for (int j = i; j < m_iActivePlannerCount; j++) m_apActivePlanners[j] = m_apActivePlanners[j + 1];
            i--;
            DeletePlanner(pPlanner);
        }
    }
    m_kCriticalSection.Leave();
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->ResetMovement();
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->ProcessMovement(fDeltaTime);
}
