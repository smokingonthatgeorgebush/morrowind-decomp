// TES3::AIPackage: how each kind lets go of its actor.
#include <float.h>
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/mobile.h>
#include <game/reference.h>

// Both helpers go through the package so that the actor is read again after
// each call, as in the original.
static inline void ReleaseActor(AIPackage* pPackage) {
    ActorAnimationController* pController = pPackage->m_pOwningActor->GetAnimationController();
    if (pController) pController->StopTurning();
    pPackage->m_pOwningActor->StopMoving();
    pPackage->m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_WAIT;
}

// The actor is given the point to go back to, or kept where it is.
static inline void SetReturnPoint(AIPackage* pPackage, const NiPoint3& kPoint) {
    if (*(const int*)&kPoint.x == 0x7F7FFFFF) {
        NiPoint3* pPosition = pPackage->m_pOwningActor->GetReferencePosition();
        pPackage->m_pOwningActor->m_kActionData.m_kHomePosition = *pPosition;
    } else {
        pPackage->m_pOwningActor->m_kActionData.m_kHomePosition = kPoint;
    }
}

void AIPackageTravel::Finalize() {
    if (m_bFinalized) return;
    m_bFinalized = true;
    m_bMoving = false;
    if (m_pPath) {
        delete m_pPath;
        m_pPath = 0;
    }
    if (m_pOwningActor) {
        SetReturnPoint(this, m_kStayPoint);
        ReleaseActor(this);
    }
    m_bDone = true;
}

void AIPackageEscort::Finalize() {
    if (m_bFinalized) return;
    m_bFinalized = true;
    m_bMoving = false;
    if (m_pPath) {
        delete m_pPath;
        m_pPath = 0;
    }
    if (m_pOwningActor) {
        SetReturnPoint(this, m_kStayPoint);
        ReleaseActor(this);
    }
    m_bDone = true;
    m_fStartGameHour = 0.0f;
}

void AIPackageFollow::Finalize() {
    if (m_bFinalized) return;
    m_bFinalized = true;
    if (m_pOwningActor) {
        SetReturnPoint(this, m_kStayPoint);
        ReleaseActor(this);
    }
    m_kPoints.clear();
    m_bDone = true;
    m_fStartGameHour = 0.0f;
}

void AIPackageActivate::Finalize() {
    if (m_bFinalized) return;
    m_bFinalized = true;
    if (m_pOwningActor) {
        ReleaseActor(this);
        if (m_pTargetReference) {
            m_pOwningActor->m_kActionData.m_kHomePosition = m_pTargetReference->m_kPosition;
        } else {
            NiPoint3* pPosition = m_pOwningActor->GetReferencePosition();
            m_pOwningActor->m_kActionData.m_kHomePosition = *pPosition;
        }
    }
    m_bDone = true;
}

void AIPackageActivate::SetTargetReference(Reference* pReference) {
    if (!pReference) m_bDone = true;
    m_pTargetReference = pReference;
}
