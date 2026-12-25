// MobManager: a step of the simulation, and the end of it.
#include <game/critical_section.h>
#include <game/iterated_list.h>
#include <game/mob_manager.h>
#include <game/projectile_manager.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiCollisionGroup.h>
#include <ni/NiNode.h>

// Members of NiCollisionGroup its own header does not declare yet. Working
// names, after the NiAVObject functions they call on every collider.
class MobCollisionGroup : public NiCollisionGroup {
public:
    ~MobCollisionGroup();                      // 0x006fd390
    void UpdateCollisionData();                // 0x006fd710
    void FindCollisions(float fDeltaTime);     // 0x006fd740
};

// MobManager::RemoveProps, which the original inlines into both functions.
static inline void RemoveAllProps(MobManager* pManager) {
    pManager->m_kCriticalSectionProps.Enter("MobManager::RemoveProps");
    while (pManager->m_kListMovingProps.m_uiCount) {
        IteratedList::Node* pNode = pManager->m_kListMovingProps.GetFirst();
        Reference* pReference = (Reference*)pNode->m_pData;
        NiNode* pCollider = pReference->m_spSceneCollisionRoot;
        if (!pCollider) pCollider = pReference->m_spSceneNode;
        pManager->m_kCriticalSectionMobs.Enter("MobManager::RemoveProps(pMovingCollisions)");
        pManager->m_pMobCollisionGroup->RemoveCollider(pCollider);
        pManager->m_kCriticalSectionMobs.Leave();
        pManager->m_kListMovingProps.RemoveNode(pNode);
    }
    pManager->m_kCriticalSectionProps.Leave();
}

void MobManager::ProcessMobs(float fDeltaTime) {
    if (fDeltaTime > 0.0f) {
        m_pProcessManager->FillProcessLists(fDeltaTime);
        m_pProcessManager->CalculateMovement(fDeltaTime);
        m_pProjectileManager->CalculateMovement();
        if (g_pWorldController->m_bCollisionEnabled && m_bMobCollisionActive) {
            m_kCriticalSectionMobs.Enter("MobManager::ProcessMobs(pMovingCollisions)");
            ((MobCollisionGroup*)m_pMobCollisionGroup)->UpdateCollisionData();
            ((MobCollisionGroup*)m_pMobCollisionGroup)->FindCollisions(fDeltaTime);
            m_kCriticalSectionMobs.Leave();
        }
        m_pProcessManager->ResolveCollisions(fDeltaTime);
        m_pProcessManager->DoNothing();
        m_pProjectileManager->ResolveCollisions(fDeltaTime);
        m_pProcessManager->Update();
        m_pProjectileManager->Update();
        m_pProcessManager->ResetMovement();
        ProcessProps(fDeltaTime);
    }
    RemoveAllProps(this);
}

// NOT MATCHING YET (0x00563390): 42 bytes, all from one register. In the
// inlined RemoveProps the original keeps the address of m_kCriticalSectionMobs
// in ebx and works out the list's each time; ours does it the other way round.
// Tried: a reference to the lock or the list, helpers for the collider and the
// list, null checks before the deletes, and the loop written out here.
MobManager::~MobManager() {
    delete m_pProcessManager;
    m_pProcessManager = 0;
    delete m_pProjectileManager;
    m_pProjectileManager = 0;
    RemoveAllProps(this);
    delete (MobCollisionGroup*)m_pMobCollisionGroup;
    m_pMobCollisionGroup = 0;
}
