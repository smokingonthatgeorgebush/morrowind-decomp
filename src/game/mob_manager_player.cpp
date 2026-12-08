// MobManager: putting the player into the simulation.
#include <game/critical_section.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiCollisionGroup.h>
#include <ni/NiNode.h>

// MobManager::AddPlayerAsCollider, which the original inlines here.
static inline void AddPlayerCollider(MobManager* pManager) {
    if (pManager->m_pProcessManager->m_pMobilePlayer) {
        pManager->m_kCriticalSectionMobs.Enter("MobManager::AddPlayerAsCollider");
        if (!pManager->m_pMobCollisionGroup->ContainsCollider(pManager->m_pProcessManager->m_pMobilePlayer->m_pReference->GetSceneGraphNode())) {
            pManager->m_pMobCollisionGroup->AddCollider(pManager->m_pProcessManager->m_pMobilePlayer->m_pReference->m_spSceneNode, -1, 1);
        }
        pManager->m_kCriticalSectionMobs.Leave();
    }
}

// NOT MATCHING YET (0x005635d0): different registers for the player pointer
// chain, as in AddPlayerAsCollider. Tried two inline accessors.
void MobManager::AddPlayerToSimulation() {
    m_pProcessManager->CreatePlayer();
    AddPlayerCollider(this);
    m_pProcessManager->m_pMobilePlayer->Simulate();
    m_pProcessManager->CheckPlayerDist();
}
