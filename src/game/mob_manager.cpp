// The mob and process managers: adding and removing actors from the
// simulation, and the AI's distance checks.
#include <game/ai_planner.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiCollisionGroup.h>
#include <ni/NiNode.h>

MobilePlayer* MobManager::GetMobilePlayer() {
    ProcessManager& kProcessManager = *m_pProcessManager;
    return kProcessManager.m_pMobilePlayer;
}

void ProcessManager::Lock(const char* pcOwner) {
    m_kCriticalSection.Enter(pcOwner);
}

void ProcessManager::Unlock() {
    m_kCriticalSection.Leave();
}

// NOT MATCHING YET (0x00563640): same code, different registers for the
// player pointer chain.
void MobManager::AddPlayerAsCollider() {
    if (m_pProcessManager->m_pMobilePlayer) {
        m_kCriticalSectionMobs.Enter("MobManager::AddPlayerAsCollider");
        if (!m_pMobCollisionGroup->ContainsCollider(m_pProcessManager->m_pMobilePlayer->m_pReference->GetSceneGraphNode())) {
            m_pMobCollisionGroup->AddCollider(m_pProcessManager->m_pMobilePlayer->m_pReference->m_spSceneNode, -1, 1);
        }
        m_kCriticalSectionMobs.Leave();
    }
}

// NOT MATCHING YET (0x005637f0): the reference and the mobile object are in
// swapped registers (edi/esi).
void MobManager::RemoveMob(Reference* pReference) {
    if (pReference) {
        MobileObject* pMobile = pReference->GetAttachedMobileObject();
        if (pMobile) {
            pMobile->EnterLeaveSimulation(false);
            switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
            case 0x41455243:   // CREA
            case 0x5F43504E:   // NPC_
                m_pProcessManager->ForgetActor(pReference);
                break;
            }
            m_kCriticalSectionMobs.Enter("MobManager::RemoveMob");
            if (m_pMobCollisionGroup && pReference->m_spSceneNode) m_pMobCollisionGroup->RemoveCollider(pReference->m_spSceneNode);
            m_kCriticalSectionMobs.Leave();
            pMobile->SetActorFlag40(true);
        }
    }
}

// The cursor is restored, so callers can be iterating the planners.
void ProcessManager::CheckPlayerDist() {
    m_kCriticalSection.Enter("ProcessManager::CheckPlayerDistance");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        if (p->m_pData) ((AIPlanner*)p->m_pData)->UpdateSimulationByDistance();
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}

// NOT MATCHING YET (0x0056f810): the original keeps the inlined
// MobileActor::IsActive flag in bl and the saved cursor on the stack; VC6
// gives us ebx for the cursor and spills the flag (same issue as the spell
// projectile collision handlers).
bool ProcessManager::CheckIfCanRest() {
    m_kCriticalSection.Enter("ProcessManager::CheckIfCanRest");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner) {
            MobileActor* pMobile = pPlanner->m_pMobileActor;
            if (pMobile) {
                bool bActive = (pMobile->m_uiActorFlags >> 2) & 1;
                if (bActive && pMobile->m_pReference) {
                    bool bDisabled = (pMobile->m_pReference->m_uiObjectFlags >> 11) & 1;
                    if (bDisabled) bActive = false;
                }
                if (bActive && !pPlanner->AllowRestingNear()) {
                    m_kAIPlanners.m_pCursor = pCursor;
                    m_kCriticalSection.Leave();
                    return false;
                }
            }
        }
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
    return true;
}
