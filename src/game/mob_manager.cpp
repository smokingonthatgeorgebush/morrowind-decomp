// The mob and process managers: adding and removing actors from the
// simulation, and the AI's distance checks.
#include <game/ai_planner.h>
#include <game/crime_event.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/object_type.h>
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
// player pointer chain. Tried locals for the process manager, the reference
// (once and twice) and the scene node, GetMobilePlayer and inline accessors,
// a local pointer to the critical section, and a pointer to the manager field.
// Retried with locals for the player and reference at each use (13 bytes, as before).
void MobManager::AddPlayerAsCollider() {
    if (m_pProcessManager->m_pMobilePlayer) {
        m_kCriticalSectionMobs.Enter("MobManager::AddPlayerAsCollider");
        if (!m_pMobCollisionGroup->ContainsCollider(m_pProcessManager->m_pMobilePlayer->m_pReference->GetSceneGraphNode())) {
            m_pMobCollisionGroup->AddCollider(m_pProcessManager->m_pMobilePlayer->m_pReference->m_spSceneNode, -1, 1);
        }
        m_kCriticalSectionMobs.Leave();
    }
}

void MobManager::RemoveMob(Reference* pReference) {
    if (pReference) {
        MobileObject* pMobile = pReference->GetAttachedMobileObject();
        if (pMobile) {
            pMobile->EnterLeaveSimulation(false);
            PhysicalObject* pBase = pReference->m_pBaseObject;
            switch (pBase->m_kObjectType.Get()) {
            case OBJECT_TYPE_CREATURE:
            case OBJECT_TYPE_NPC:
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

// A copy of MobileActor::IsActive, which these loops inline.
static inline bool IsMobileActive(MobileActor* pMobile) {
    bool bActive = (pMobile->m_uiActorFlags >> 2) & 1;
    if (bActive && pMobile->m_pReference) {
        bool bDisabled = (pMobile->m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

// NOT MATCHING YET (0x0056f1d0): the inlined activity test, as in CheckIfCanRest.
void ProcessManager::ResetConstantVelocities() {
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->StopImpulse();
    m_kCriticalSection.Enter("ProcessManager::ResetConstantVelocities");
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)) pPlanner->StopImpulse();
    }
    m_kCriticalSection.Leave();
}

// NOT MATCHING YET (0x0056f440): the inlined activity test, as in CheckIfCanRest.
void ProcessManager::ResolveCollisions(float fDeltaTime) {
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->ProcessCollisions(fDeltaTime);
    m_kCriticalSection.Enter("ProcessManager::ResolveCollisions");
    for (int i = 0; i < m_iActivePlannerCount; i++) {
        AIPlanner* pPlanner = m_apActivePlanners[i];
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)) {
            pPlanner->ProcessCollisions(fDeltaTime);
        }
    }
    m_kCriticalSection.Leave();
}

// NOT MATCHING YET (0x0056f780): the inlined activity test, as in CheckIfCanRest.
bool ProcessManager::IsFighting() {
    m_kCriticalSection.Enter("ProcessManager::IsFighting");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)
            && pPlanner->m_pMobileActor->GetFlagInCombat()) {
            m_kAIPlanners.m_pCursor = pCursor;
            m_kCriticalSection.Leave();
            return true;
        }
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
    return false;
}

// NOT MATCHING YET (0x0056f9e0): the inlined activity test, as in CheckIfCanRest.
void ProcessManager::ResetMovement() {
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->StopMovement();
    m_kCriticalSection.Enter("ProcessManager::ResetMovement");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)) pPlanner->StopMovement();
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}

// NOT MATCHING YET (0x0056fa80): the inlined activity test, as in CheckIfCanRest.
void ProcessManager::ResetCollisionGroup() {
    if (m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->ResetCollisionGroup();
    m_kCriticalSection.Enter("ProcessManager::ResetCollisionGroup");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)) pPlanner->ResetCollisionGroup();
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}

// NOT MATCHING YET (0x00570ea0): the inlined activity test, as in CheckIfCanRest.
void ProcessManager::ClampAllActors() {
    if (m_pMobilePlayer && m_pMobilePlayer->m_pAIPlanner) m_pMobilePlayer->m_pAIPlanner->ClearCollidingReference();
    m_kCriticalSection.Enter("ProcessManager::ClampAllActors");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)) pPlanner->ClearCollidingReference();
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}

void ProcessManager::ResetActors() {
    m_kCriticalSection.Enter("ProcessManager::ResetActors");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner) ResetActor(pPlanner->m_pMobileActor);
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}

void MobManager::RemoveProps() {
    m_kCriticalSectionProps.Enter("MobManager::RemoveProps");
    while (m_kListMovingProps.m_uiCount) {
        IteratedList::Node* pNode = m_kListMovingProps.GetFirst();
        Reference* pReference = (Reference*)pNode->m_pData;
        NiNode* pCollider = pReference->m_spSceneCollisionRoot;
        if (!pCollider) pCollider = pReference->m_spSceneNode;
        m_kCriticalSectionMobs.Enter("MobManager::RemoveProps(pMovingCollisions)");
        m_pMobCollisionGroup->RemoveCollider(pCollider);
        m_kCriticalSectionMobs.Leave();
        m_kListMovingProps.RemoveNode(pNode);
    }
    m_kCriticalSectionProps.Leave();
}

// NOT MATCHING YET (0x00563c10): the original calls the last
// ResetCollisionGroup instead of jumping to it (2 bytes). Tried: a reference or
// pointer to the process manager, GetMobilePlayer and an inline helper, and an
// explicit return after the call.
void MobManager::RemoveAllMobs() {
    m_kCriticalSectionMobs.Enter("MobManager::RemoveAllMobs(pMovingCollisions)");
    if (m_pMobCollisionGroup) m_pMobCollisionGroup->RemoveAll();
    m_kCriticalSectionMobs.Leave();
    RemoveProps();
    m_pProcessManager->RemoveAllPlanners();
    if (m_pProcessManager->m_pMobilePlayer) m_pProcessManager->m_pMobilePlayer->ResetCollisionGroup();
}

// NOT MATCHING YET (0x0056fb20): the inlined activity test spills its bool, as in
// CheckIfCanRest.
void ProcessManager::SinglecastMessage(CrimeEvent kEvent) {
    if (kEvent.m_pWitnesses->m_uiCount) {
        AIPlanner* pPlanner = (AIPlanner*)kEvent.m_pWitnesses->GetFirst()->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)) {
            m_kCriticalSection.Enter("ProcessManager::SinglecastMessage");
            if (pPlanner == m_pMobilePlayer->m_pAIPlanner || m_kAIPlanners.Contains(pPlanner)) {
                pPlanner->WitnessCrime(kEvent);
            }
            m_kCriticalSection.Leave();
        }
    }
}

// NOT MATCHING YET (0x0056fbf0): the inlined activity test spills its bool, as in
// CheckIfCanRest.
void ProcessManager::MulticastMessage(CrimeEvent kEvent) {
    m_kCriticalSection.Enter("ProcessManager::MulticastMessage");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* p = m_kAIPlanners.GetFirst(); p; p = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner && pPlanner->m_pMobileActor && IsMobileActive(pPlanner->m_pMobileActor)
            && kEvent.m_pWitnesses->Contains(pPlanner)) {
            pPlanner->WitnessCrime(kEvent);
        }
    }
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}
