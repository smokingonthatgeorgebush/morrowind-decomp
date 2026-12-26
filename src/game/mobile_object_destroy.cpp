// MobileObject's destructor.
#include <game/ai_planner.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/collision_group.h>
#include <game/pointer_assign.h>
#include <game/point_argument.h>
#include <game/reference.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// Working name.
static inline void ClearCollision(Collision* pCollision) {
    pCollision->m_bValid = false;
    pCollision->m_ucCollisionType = 6;
    pCollision->m_fTime = 0.0f;
    pCollision->m_kPoint = NiPoint3::ZERO;
    pCollision->m_kObjectPosition = NiPoint3::ZERO;
    CopyPoint(&pCollision->m_kVelocity, &NiPoint3::ZERO);
    pCollision->SetNormal(NiPoint3::ZERO);
    AssignPointer(pCollision->m_spColliderRoot, 0);
    pCollision->m_pColliderRef = 0;
    pCollision->m_ucProcessingState = 2;
    AssignPointer(pCollision->m_spNode34, 0);
}

// Takes the object out of the collisions that other actors hold. The last test
// is wrong in the original: it only lets an actor without collisions through.
static inline void ForgetCollisions(MobileObject* pThis, Reference* pReference) {
    if (g_pWorldController->m_pMobManager) {
        ProcessManager* pProcessManager = g_pWorldController->m_pMobManager->m_pProcessManager;
        IteratedList* pPlanners = &pProcessManager->m_kAIPlanners;
        pProcessManager->Lock("MobileObject::~MobileObject");
        IteratedList::Node* pCursor = pPlanners->m_pCursor;
        for (IteratedList::Node* pNode = pPlanners->GetFirst(); pNode; pNode = pPlanners->GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
            MobileActor* pMobile = pPlanner->m_pMobileActor;
            if (pMobile && pMobile != pThis) {
                for (int i = 0; i < pMobile->m_ucCountCollisionResults; i++) {
                    Collision* pCollision = &pMobile->m_pCollisions[i];
                    if (pCollision->m_pColliderRef == pReference && !pMobile->m_pCollisions) ClearCollision(pCollision);
                }
            }
        }
        pPlanners->m_pCursor = pCursor;
        g_pWorldController->m_pMobManager->m_pProcessManager->Unlock();
    }
}

MobileObject::~MobileObject() {   // 0x0055e490
    Reference* pReference = m_pReference;
    if (g_pWorldController && pReference) {
        if (g_pWorldController->m_pVFXManager) g_pWorldController->m_pVFXManager->RemoveForReference(pReference);
        ForgetCollisions(this, pReference);
    }
    delete (CollisionGroup*)m_pCollisionGroup;
    delete[] m_pCollisions;
    RemoveLight();
    Initialize();
}
