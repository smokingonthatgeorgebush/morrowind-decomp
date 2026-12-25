// TES3::AIPlanner: the active package and the actor the planner drives.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/mobile_active.h>
#include <game/reference.h>
#include <game/world_controller.h>

AIPackage* AIPlanner::GetActivePackage() {
    if (m_iNextOpenPackageIndex && m_iCurrentPackageIndex != -1) return m_apPackages[m_iCurrentPackageIndex];
    return 0;
}

bool AIPlanner::IsActivePackageDone() {
    bool bDone = false;
    AIPackage* pPackage = GetActivePackage();
    if (pPackage) return pPackage->m_bDone;
    if (!m_pCurrentPackageConfig) bDone = true;
    return bDone;
}

void AIPlanner::AssignMobileActor(MobileActor* pMobile) {
    if (pMobile) {
        m_pMobileActor = pMobile;
        m_iRefCount++;
        pMobile->SetupCollision();
        m_pMobileActor->SetCorpseHourstamp(0);
    }
}

// The player may rest near an actor that is gone, inactive, dead or dying,
// deep in water, or not inclined to fight the player.
bool AIPlanner::AllowRestingNear() {
    MobileActor* pMobile = m_pMobileActor;
    if (!pMobile) return true;
    if (!pMobile->IsActiveInline()) return true;
    unsigned char ucState = pMobile->m_kActionData.m_ucAnimStateAttack;
    if (ucState == ATTACK_STATE_DEAD || ucState == ATTACK_STATE_DYING) return true;
    if (pMobile->IsUnderwater(64.0f)) return true;
    if (m_pMobileActor->GetActionWeightFight((MobileActor*)g_pWorldController->GetMobilePlayer()) < 100.0f) return true;
    return false;
}

void AIPlanner::EnterLeaveSimulation(bool bEnter) {
    if (m_pMobileActor) {
        if (!bEnter) m_fDeltaTime = 0.0f;
        m_pMobileActor->EnterLeaveSimulation(bEnter);
    }
}
