// The projectile manager: steps, saves and clears the active projectiles.
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/object.h>
#include <game/projectile_manager.h>
#include <game/reference.h>
#include <game/tes3_file.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

extern unsigned char g_bUpdatingProjectiles;   // 0x007d1870: working name

static inline void RemoveProjectileNode(ProjectileManager* pManager, IteratedList::Node* pNode) {
    pManager->m_kCriticalSection.Enter("ProjectileManager::RemoveProjectile");
    pManager->m_kActiveProjectiles.RemoveNode(pNode);
    pManager->m_kCriticalSection.Leave();
}

ProjectileManager::ProjectileManager() {
}

// A projectile whose node is still a collider is left alone.
static __forceinline void ClearList(ProjectileManager* pManager) {
    pManager->m_kCriticalSection.Enter("ProjectileManager::ClearProjectileList");
    for (IteratedList::Node* p = pManager->m_kActiveProjectiles.GetFirst(); p; p = pManager->m_kActiveProjectiles.GetNext()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile && p) {
            Reference* pReference = pProjectile->m_pReference;
            g_pWorldController->m_pMobManager->RemoveMob(pReference);
            Reference* pStillThere = pProjectile->m_pReference;
            if (!g_pWorldController->m_pMobManager->ContainsCollider(pStillThere->m_spSceneNode)) {
                delete pProjectile;
                RemoveProjectileNode(pManager, p);
            }
        }
    }
    pManager->m_kCriticalSection.Leave();
}

void ProjectileManager::ClearProjectileList() {
    ClearList(this);
}

ProjectileManager::~ProjectileManager() {
    ClearList(this);
}

void ProjectileManager::DisableProjectile(MobileProjectile* pProjectile) {
    m_kCriticalSection.Enter("ProjectileManager::DisableProjectile");
    if (m_kActiveProjectiles.FindData(pProjectile)) pProjectile->EnterLeaveSimulation(false);
    m_kCriticalSection.Leave();
}

void ProjectileManager::CalculateMovement() {
    m_kCriticalSection.Enter("ProjectileManager::CalculateMovement");
    for (IteratedList::Node* p = m_kActiveProjectiles.GetFirst(); p; p = m_kActiveProjectiles.GetNext()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile) {
            float fDeltaTime = g_pWorldController->m_fDeltaTime;
            pProjectile->ProcessMovement(fDeltaTime);
        }
    }
    m_kCriticalSection.Leave();
}

void ProjectileManager::ResolveCollisions(float fDeltaTime) {
    m_kCriticalSection.Enter("ProjectileManager::ResolveCollisions");
    for (IteratedList::Node* p = m_kActiveProjectiles.GetFirst(); p; p = m_kActiveProjectiles.GetNext()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile) {
            IteratedList::Node* pCursor = m_kActiveProjectiles.m_pCursor;
            pProjectile->GatherCollisions(fDeltaTime);
            pProjectile->ResolveCollisions();
            m_kActiveProjectiles.m_pCursor = pCursor;
        }
    }
    m_kCriticalSection.Leave();
}

void ProjectileManager::SaveProjectiles(TES3File* pFile) {
    m_kCriticalSection.Enter("ProjectileManager::SaveProj");
    if (!m_kActiveProjectiles.m_uiCount) {
        m_kCriticalSection.Leave();
        return;
    }
    BaseObject kRecord;
    kRecord.m_kObjectType.Set('JORP');
    kRecord.WriteFileHeader(pFile);
    for (IteratedList::Node* p = m_kActiveProjectiles.GetFirst(); p; p = m_kActiveProjectiles.GetNext()) {
        char acData[0xB8];
        ((MobileProjectile*)p->m_pData)->SerializeExtraData(acData);
        pFile->WriteChunkData('MANP', acData, sizeof(acData));
    }
    m_kCriticalSection.Leave();
    pFile->EndRecord();
}

MobileProjectile* ProjectileManager::CreateProjectile(Object* pObject, MobileActor* pFiringActor) {
    NiPoint3 kPosition = NiPoint3::ZERO;
    NiPoint3 kOrientation = NiPoint3::ZERO;
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    Reference* pReference = pData->CreateReference(pObject, &kPosition, &kOrientation);
    return new MobileProjectile(pReference, pFiringActor);
}

// NOT MATCHING YET (0x00575410): the inlined activity test spills its bool, as
// in ProcessManager::CheckIfCanRest.
void ProjectileManager::Update() {
    g_bUpdatingProjectiles = true;
    m_kCriticalSection.Enter("ProjectileManager::Update");
    for (IteratedList::Node* p = m_kActiveProjectiles.GetFirst(); p; p = m_kActiveProjectiles.GetNext()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile) {
            bool bActive = (pProjectile->m_uiActorFlags >> 2) & 1;
            if (bActive && pProjectile->m_pReference) {
                bool bDisabled = (pProjectile->m_pReference->m_uiObjectFlags >> 11) & 1;
                if (bDisabled) bActive = false;
            }
            if (bActive) pProjectile->UpdateVisuals();
            if (pProjectile->m_ucFlagExpire && p) {
                g_pWorldController->m_pMobManager->RemoveMob(pProjectile->m_pReference);
                if (!g_pWorldController->m_pMobManager->ContainsCollider(pProjectile->m_pReference->m_spSceneNode)) {
                    delete pProjectile;
                    RemoveProjectileNode(this, p);
                }
            }
        }
    }
    m_kCriticalSection.Leave();
    g_bUpdatingProjectiles = false;
}
