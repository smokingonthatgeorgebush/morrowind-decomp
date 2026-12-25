// CollisionResolver: a moving object that hits a mobile.
#include <float.h>
#include <game/animation_data.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

#define DOOR_SPEED 1.5707964f        // radians in a second
#define DOOR_OPEN_ANGLE 1.5707964f   // from the closed position
#define PUSH_FACTOR 1.05f            // the mobile stays ahead of what pushes it

static inline const NiPoint3& GetVelocity(NiAVObject* pNode) {
    return pNode->m_pkVelocities ? *(const NiPoint3*)pNode->m_pkVelocities : NiPoint3::ZERO;
}

// Stops a turning door that the mobile is in the way of, and takes back its
// last step. False when it turns away from the mobile.
static inline bool JamDoor(CollisionResolver* pResolver, Reference* pDoor, MobileObject* pMobile) {
    NiPoint3 kOrientation;
    if (pDoor->TestActionFlag(ACTION_FLAG_DOOR_CLOSING)) {
        if (pResolver->IsInFrontOfDoor(pDoor, *pMobile->GetPosition(), 0)) return false;
        pDoor->SetActionFlag(ACTION_FLAG_DOOR_JAMMED_CLOSING);
        pDoor->ClearActionFlag(ACTION_FLAG_DOOR_CLOSING);
        pDoor->GetAttachedOrientation(kOrientation);
        kOrientation.z += g_pWorldController->m_fDeltaTime * DOOR_SPEED;
        float fOpen = pDoor->m_kOrientation.z + DOOR_OPEN_ANGLE;
        if (kOrientation.z > fOpen) kOrientation.z = fOpen;
        pDoor->SetAttachedOrientation(kOrientation);
        NODE_TRANSFORM(pDoor->m_spSceneNode)->SetLocalRotation(pDoor->GetRotationMatrix(false));
    } else if (pDoor->TestActionFlag(ACTION_FLAG_DOOR_OPENING)) {
        if (!pResolver->IsInFrontOfDoor(pDoor, *pMobile->GetPosition(), 0)) return false;
        pDoor->SetActionFlag(ACTION_FLAG_DOOR_JAMMED_OPENING);
        pDoor->ClearActionFlag(ACTION_FLAG_DOOR_OPENING);
        pDoor->GetAttachedOrientation(kOrientation);
        kOrientation.z -= g_pWorldController->m_fDeltaTime * DOOR_SPEED;
        if (kOrientation.z < pDoor->m_kOrientation.z) kOrientation.z = pDoor->m_kOrientation.z;
        pDoor->SetAttachedOrientation(kOrientation);
        NODE_TRANSFORM(pDoor->m_spSceneNode)->SetLocalRotation(pDoor->GetRotationMatrix(false));
    } else {
        return true;
    }
    if (pDoor->GetAttachedAnimationData()) pDoor->GetAttachedAnimationData()->UpdateTextKeys(0);
    else pDoor->m_spSceneNode->Update(0.0f, false, true);
    g_pDataHandler->RemoveSound(0, pDoor);
    return true;
}

// Gives the mobile the object's velocity on top of its own.
static inline void PushMobile(MobileObject* pMobile, NiNode* pNode, Reference* pObject) {
    const NiPoint3& kObject = GetVelocity(pObject->m_spSceneNode);
    NiPoint3 kPush(kObject.x * PUSH_FACTOR, kObject.y * PUSH_FACTOR, kObject.z * PUSH_FACTOR);
    const NiPoint3& kOwn = GetVelocity(pNode);
    NiPoint3 kVelocity(kPush.x + kOwn.x, kPush.y + kOwn.y, kPush.z + kOwn.z);
    if (_isnan(kVelocity.x)) {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        ReportWarning("CollisionResolver::PropTransferVelocity qnan %s", pMobile->m_pReference->m_pBaseObject->GetObjectID());
        g_bSuppressWarningDialog = bSuppress;
        pNode->SetVelocity(NiPoint3::ZERO);
        return;
    }
    pNode->SetVelocity(kVelocity);
}

void CollisionResolver::PropTransferVelocity(MobileObject* pMobile, Collision* pCollision) {   // 0x00551af0
    Reference* pObject = pCollision->m_pColliderRef;
    PhysicalObject* pBase = pObject->m_pBaseObject;
    int iType = pBase->m_kObjectType.Get();
    if (iType != OBJECT_TYPE_CONTAINER_CLONE && iType != OBJECT_TYPE_ACTIVATOR) {
        if (iType != OBJECT_TYPE_DOOR) return;
        if (!JamDoor(this, pObject, pMobile)) return;
    }
    MobileActor* pActor = (MobileActor*)pMobile;   // only actors come here
    for (int i = 0; i < 2; i++) {
        if (!pActor->m_apMoreCollidingReferences[i]) {
            pActor->m_apMoreCollidingReferences[i] = pObject;
            break;
        }
    }
    NiNode* pNode = pMobile->m_pReference->m_spSceneNode;
    if (pObject != pActor->m_pCollidingReference) PushMobile(pMobile, pNode, pObject);
}
