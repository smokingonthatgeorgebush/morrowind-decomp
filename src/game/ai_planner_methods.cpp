// TES3::AIPlanner: package storage and what it passes on to its actor.
#include <string.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

AIPlanner::AIPlanner() {
    m_pMobileActor = 0;
    memset(m_apPackages, 0, sizeof(m_apPackages));
    m_iRefCount = 0;
    m_iNextOpenPackageIndex = 0;
    m_iCurrentPackageIndex = 0;
    m_pCurrentPackageConfig = 0;
    m_fDeltaTime = 0.0f;
}

void AIPlanner::Shutdown() {
    if (m_pMobileActor) {
        m_pMobileActor->SetActorFlag40(true);
        m_pMobileActor->m_pAIPlanner = 0;
    }
    m_pMobileActor = 0;
    RemovePackages(true);
    m_iRefCount = 0;
    m_pCurrentPackageConfig = 0;
}

// NOT MATCHING YET (0x00564c50): the original sets the done flag before loading
// the vtable (5 bytes). Tried: an inline helper and a typed interface pointer.
void AIPlanner::RemoveCurrentPackage() {
    if (m_iCurrentPackageIndex > -1) {
        if (m_iNextOpenPackageIndex) {
            AIPackage* pPackage = m_apPackages[m_iCurrentPackageIndex];
            if (pPackage) {
                pPackage->m_bDone = true;
                ((AIPackageInterface*)pPackage)->VirtualSlot10();
            }
        }
        delete (AIPackageInterface*)m_apPackages[m_iCurrentPackageIndex];
        m_apPackages[m_iCurrentPackageIndex] = 0;
        CompactPackages();
    }
}

void AIPlanner::CompactPackages() {
    if (m_iNextOpenPackageIndex) {
        int i = 0;
        while (i < m_iNextOpenPackageIndex) {
            if (m_apPackages[i]) {
                i++;
                continue;
            }
            int j;
            for (j = i + 1; j < 32; j++) {
                if (m_apPackages[j]) goto found;
            }
            m_iNextOpenPackageIndex = i;
            continue;
        found:
            m_apPackages[i] = m_apPackages[j];
            m_apPackages[j] = 0;
        }
    }
}

void AIPlanner::AddPackageAtEnd(AIPackage* pPackage) {
    if (m_iNextOpenPackageIndex < 32) {
        m_apPackages[m_iNextOpenPackageIndex] = pPackage;
        m_iNextOpenPackageIndex++;
    }
    if (m_iCurrentPackageIndex > m_iNextOpenPackageIndex - 1) m_iCurrentPackageIndex = m_iNextOpenPackageIndex - 1;
    if (m_iCurrentPackageIndex < 0) m_iCurrentPackageIndex = 0;
}

void AIPlanner::RemoveMobileActor(MobileActor* pMobile) {
    if (m_pMobileActor && m_pMobileActor == pMobile) {
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        if (pPlayer) {
            IteratedList* pList = pPlayer->GetTargetActorList();
            if (pList->m_uiCount) {
                pList->RemoveData(pMobile);
                if (!pList->m_uiCount) pPlayer->m_uiActorFlags &= ~0x10000;
            }
        }
        if (m_pMobileActor->m_cActorType != 2) m_pMobileActor->m_pAIPlanner = 0;
        m_pMobileActor = 0;
        m_iRefCount--;
    }
}

void AIPlanner::ProcessMovement(float fTime) {
    if (m_pMobileActor) m_pMobileActor->ProcessMovement(m_fDeltaTime + fTime);
}

void AIPlanner::ProcessCollisions(float fDeltaTime) {
    if (m_pMobileActor) {
        m_pMobileActor->GatherCollisions(fDeltaTime);
        m_pMobileActor->ResolveCollisions();
    }
}

void AIPlanner::Simulate() {
    if (m_pMobileActor) m_pMobileActor->Simulate();
}

void AIPlanner::StopMovement() {
    if (m_pMobileActor) {
        bool bUnknown = (m_pMobileActor->m_uiActorFlags >> 9) & 1;
        if (!bUnknown) m_pMobileActor->SetInstantVelocity(NiPoint3::ZERO);
    }
}

void AIPlanner::ResetMovement() {
    if (m_pMobileActor) {
        m_pMobileActor->SetInstantVelocity(NiPoint3::ZERO);
        m_pMobileActor->DecideActionAI();
    }
    if (m_pMobileActor) m_pMobileActor->ProcessCommittedCrimes();
}

void AIPlanner::StopImpulse() {
    if (m_pMobileActor) m_pMobileActor->SetImpulseVelocity(NiPoint3::ZERO);
}

void AIPlanner::ResetCollisionGroup() {
    if (m_pMobileActor) m_pMobileActor->ResetCollisionGroup();
}

void AIPlanner::UpdateSimulationByDistance() {
    if (m_pMobileActor) m_pMobileActor->EnterLeaveSimulationByDistance();
}

void AIPlanner::ClearCollidingReference() {
    MobileActor* pMobile = m_pMobileActor;
    if (pMobile) {
        unsigned int uiFlags = pMobile->m_uiActorFlags & ~0x200000;
        pMobile->m_iUnknown230 = 1;
        pMobile->m_uiActorFlags = uiFlags;
        pMobile->m_pCollidingReference = 0;
    }
}
