// TES3::ProcessManager: dropping every actor's AI.
#include <game/ai_planner.h>
#include <game/mob_manager.h>

inline void ProcessManager::RemovePlanner(AIPlanner* pPlanner) {
    m_kCriticalSection.Enter("ProcessManager::RemovePlanner");
    m_kAIPlanners.RemoveData(pPlanner);
    PooledList* pQueue = &m_kPlannerQueue;
    PooledList::Node* pNode = pQueue->FindInline(pPlanner);
    if (pNode) pQueue->RemoveInline(pNode);
    m_kCriticalSection.Leave();
}

void ProcessManager::RemoveAllPlanners() {
    m_kCriticalSection.Enter("ProcessManager::RemoveAllPlanners");
    while (m_kAIPlanners.m_uiCount) {
        AIPlanner* pPlanner = (AIPlanner*)m_kAIPlanners.GetFirst()->m_pData;
        if (pPlanner) {
            pPlanner->EnterLeaveSimulation(false);
            pPlanner->ResetCollisionGroup();
            RemovePlanner(pPlanner);
            pPlanner->Shutdown();
            operator delete(pPlanner);
        }
    }
    m_kCriticalSection.Leave();
}
