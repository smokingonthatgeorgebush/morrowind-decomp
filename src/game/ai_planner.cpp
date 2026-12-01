// TES3::AIPlanner: the active package and the actor the planner drives.
#include <game/ai_planner.h>
#include <game/mobile.h>

AIPackage* AIPlanner::GetActivePackage() {
    if (m_iNextOpenPackageIndex && m_iCurrentPackageIndex != -1) return m_apPackages[m_iCurrentPackageIndex];
    return 0;
}

void AIPlanner::AssignMobileActor(MobileActor* pMobile) {
    if (pMobile) {
        m_pMobileActor = pMobile;
        m_iRefCount++;
        pMobile->SetupCollision();
        m_pMobileActor->FUN_0052d2f0(0);
    }
}

void AIPlanner::EnterLeaveSimulation(bool bEnter) {
    if (m_pMobileActor) {
        if (!bEnter) m_fDeltaTime = 0.0f;
        m_pMobileActor->EnterLeaveSimulation(bEnter);
    }
}
