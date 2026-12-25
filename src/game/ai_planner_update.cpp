// AIPlanner: the packages from one frame to the next.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

// Working name: every friend of the actor has the same friends afterwards.
void ShareFriends(MobileActor* pActor);   // 0x005648e0

// A script that sets an AI package only leaves its settings here.
static inline void StartConfiguredPackage(AIPlanner* pPlanner) {
    AIPackageConfig* pConfig = (AIPackageConfig*)pPlanner->m_pCurrentPackageConfig;
    if (pConfig && pPlanner->m_pMobileActor && pPlanner->m_pMobileActor->IsActiveInline() && *(int*)pConfig) {
        pPlanner->RemovePackages(true);
        g_pWorldController->m_pMobManager->m_pProcessManager->AddConfiguredPackage(pConfig, pPlanner->m_pMobileActor);
        pPlanner->m_pMobileActor->SetAIPackage((AIPackageConfig*)pPlanner->m_pCurrentPackageConfig);
        pPlanner->m_pCurrentPackageConfig = 0;
        ShareFriends(pPlanner->m_pMobileActor);
    }
}

// AIPlanner::GetActivePackage, inlined.
static inline AIPackage* FindActivePackage(AIPlanner* pPlanner) {
    if (pPlanner->m_iNextOpenPackageIndex && pPlanner->m_iCurrentPackageIndex != -1) {
        return pPlanner->m_apPackages[pPlanner->m_iCurrentPackageIndex];
    }
    return 0;
}

static inline void FinishPackage(AIPackage* pPackage) {
    pPackage->SetDone(true);
    pPackage->Finalize();
}

// AIPlanner::RemovePackage, inlined.
static inline void RemovePackageAt(AIPlanner* pPlanner, int iIndex) {
    AIPackage* pPackage = FindActivePackage(pPlanner);
    if (pPackage && pPlanner->m_apPackages[iIndex] == pPackage) FinishPackage(pPackage);
    for (int i = 0; i < pPlanner->m_iNextOpenPackageIndex; i++) {
        if (i == iIndex) {
            delete pPlanner->m_apPackages[i];
            pPlanner->m_apPackages[i] = 0;
            break;
        }
    }
    pPlanner->CompactPackages();
}

void AIPlanner::UpdatePackages() {   // 0x00565090
    if (!m_pMobileActor || !m_pMobileActor->IsActiveInline()) return;
    int iBehavior = m_pMobileActor->m_kActionData.m_cAIBehaviorState;
    if (m_pCurrentPackageConfig) {
        switch (iBehavior) {
        case AI_BEHAVIOR_ATTACK:
            m_pMobileActor->StopCombat(true);
            break;
        case AI_BEHAVIOR_ALARMED:
            m_pMobileActor->ResetCombatState();
            break;
        case AI_BEHAVIOR_PURSUE:
            m_pMobileActor->StopPursuit();
            break;
        case AI_BEHAVIOR_FLEE:
            m_pMobileActor->StopFleeing(PATH_FAILURE_NONE);
            break;
        case AI_BEHAVIOR_CORPSE_FLOATING_UP:
        case AI_BEHAVIOR_CORPSE_FALLING:
        case AI_BEHAVIOR_FORCED_CAST:
            return;
        }
        StartConfiguredPackage(this);
    } else {
        switch (iBehavior) {
        case AI_BEHAVIOR_HELLO:
        case AI_BEHAVIOR_ATTACK:
        case AI_BEHAVIOR_PURSUE:
        case AI_BEHAVIOR_FLEE:
        case AI_BEHAVIOR_ALARMED:
        case AI_BEHAVIOR_11:
        case AI_BEHAVIOR_GREET:
        case AI_BEHAVIOR_13:
        case AI_BEHAVIOR_CORPSE_FLOATING_UP:
        case AI_BEHAVIOR_CORPSE_FALLING:
        case AI_BEHAVIOR_FORCED_CAST:
            return;
        }
        if (m_pMobileActor->GetActorBit(16)) return;
    }
    if (m_iNextOpenPackageIndex && m_iCurrentPackageIndex > -1) {
        if (!m_apPackages[m_iCurrentPackageIndex]) {
            m_iCurrentPackageIndex++;
            if (m_iCurrentPackageIndex >= m_iNextOpenPackageIndex) m_iCurrentPackageIndex = 0;
        }
        if (m_apPackages[m_iCurrentPackageIndex]->m_bDone) {
            m_apPackages[m_iCurrentPackageIndex]->Finalize();
            AIPackage* pPackage = m_apPackages[m_iCurrentPackageIndex];
            if (pPackage->m_bReset) {
                pPackage->m_bDone = false;
                pPackage->m_bStarted = false;
            } else {
                RemovePackageAt(this, m_iCurrentPackageIndex);
                m_iCurrentPackageIndex--;
            }
            m_iCurrentPackageIndex++;
            if (m_iCurrentPackageIndex >= m_iNextOpenPackageIndex) m_iCurrentPackageIndex = 0;
        }
        if (m_iNextOpenPackageIndex) {
            if (m_pMobileActor && m_pMobileActor->IsActiveInline()) m_apPackages[m_iCurrentPackageIndex]->Update();
        } else {
            m_iCurrentPackageIndex = -1;
        }
    } else {
        m_iCurrentPackageIndex = -1;
    }
    m_pMobileActor->m_kActionData.m_sCountAIPackages = m_iCurrentPackageIndex;
}
