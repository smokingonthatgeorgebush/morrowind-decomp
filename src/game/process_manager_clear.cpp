// TES3::ProcessManager: dropping every actor's AI, and its destruction.
#include <game/ai_planner.h>
#include <game/mob_manager.h>
#include <game/mobile.h>

inline void ProcessManager::RemovePlanner(AIPlanner* pPlanner) {
    m_kCriticalSection.Enter("ProcessManager::RemovePlanner");
    m_kAIPlanners.RemoveData(pPlanner);
    m_kPlannerQueue.RemoveData(pPlanner);
    m_kCriticalSection.Leave();
}

inline void ProcessManager::DeletePlanner(AIPlanner* pPlanner) {
    if (pPlanner) {
        pPlanner->EnterLeaveSimulation(false);
        pPlanner->ResetCollisionGroup();
        RemovePlanner(pPlanner);
        delete pPlanner;
    }
}

void ProcessManager::RemoveAllPlanners() {
    m_kCriticalSection.Enter("ProcessManager::RemoveAllPlanners");
    while (m_kAIPlanners.GetCount()) {
        DeletePlanner((AIPlanner*)m_kAIPlanners.GetFirst()->m_pData);
    }
    m_kCriticalSection.Leave();
}

// Starts with what RemoveAllPlanners does, under the same lock label.
ProcessManager::~ProcessManager() {   // 0x0056e910
    m_kCriticalSection.Enter("ProcessManager::RemoveAllPlanners");
    while (m_kAIPlanners.GetCount()) {
        DeletePlanner((AIPlanner*)m_kAIPlanners.GetFirst()->m_pData);
    }
    m_kCriticalSection.Leave();
    if (m_pMobilePlayer) {
        DeletePlanner(m_pMobilePlayer->m_pAIPlanner);
        m_pMobilePlayer->m_pAIPlanner = 0;
        delete m_pMobilePlayer;
    }
}
