// TES3::AIPlanner: the active package and the actor the planner drives.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/mobile.h>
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
// NOT MATCHING YET (0x00564fa0): the inlined active test. The original keeps
// the flag in al and tests it again after the reference check; ours spills
// it and branches early, whatever the source shape (same as the spell
// projectile handlers and AIPackage::SetTargetActorAsFriendIfActive).
bool AIPlanner::AllowRestingNear() {
    MobileActor* pMobile = m_pMobileActor;
    if (!pMobile) return true;
    bool bActive = (pMobile->m_uiActorFlags >> 2) & 1;
    if (bActive && pMobile->m_pReference) {
        bool bDisabled = (pMobile->m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) return true;
    }
    if (!bActive) return true;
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
