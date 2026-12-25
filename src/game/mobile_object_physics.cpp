// MobileObject: what it can collide with around it, and gravity.
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

// Makes the references of a list something the object collides with. Working name.
void MobileObject::AddCollisionReferences(IteratedList* pReferences) {   // 0x0055ed70
    if (m_pCollisionGroup && pReferences) {
        IteratedList::Node* pCursor = pReferences->m_pCursor;
        for (IteratedList::Node* pNode = pReferences->GetFirst(); pNode; pNode = pReferences->GetNext()) {
            Reference* pReference = (Reference*)pNode->m_pData;
            if (pReference && m_pCollisionGroup) {
                pReference->AddToCollisionGroup(m_pCollisionGroup);
                SetActorFlag40(false);
            }
        }
        pReferences->m_pCursor = pCursor;
        SetActorFlag40(false);
    }
}

// Collects what is near when the object has come to another part of its cell,
// or when it has to be done again, then lets it fall.
void MobileObject::PhysicsC() {   // 0x0055edd0
    if (!IsActive(this)) return;
    int iSubCellX;
    int iSubCellY;
    const NiPoint3& kPosition = m_pReference->m_kPosition;
    IteratedList* pReferences = g_pDataHandler->GetCollisionReferenceList(&kPosition.x, &iSubCellX, &iSubCellY);
    if (m_sCollisionSubCellX != iSubCellX || m_sCollisionSubCellY != iSubCellY || GetActorBit(6)) {
        ResetCollisionGroup();
        m_sCollisionSubCellX = (short)iSubCellX;
        m_sCollisionSubCellY = (short)iSubCellY;
        AddCollisionReferences(pReferences);
    }
    if (g_pWorldController->m_bCollisionEnabled && GetActorBit(5) && GetActorBit(4)) {
        float fDeltaTime = g_pWorldController->m_fDeltaTime;
        const float* pfGravity = g_pWorldController->m_pMobManager->m_afGravity;
        NiPoint3 kFall(pfGravity[0] * fDeltaTime, pfGravity[1] * fDeltaTime, pfGravity[2] * fDeltaTime);
        UpdateConstantVelocity(kFall);
    }
}
