// TES3::AIPackage: walking to a point and ending a path.
#include <float.h>
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/mobile.h>

bool AIPackage::IsRunning() {
    if (!m_bStarted && !m_bDone) {
        m_bFinalized = false;
        return false;
    }
    return true;
}

// FLT_MAX in x means there is nowhere to go. Returns true once there.
bool AIPackage::WalkToTarget() {
    if (*(int*)m_afTargetPosition == 0x7F7FFFFF) {
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = -1;
        m_bMoving = false;
    } else {
        NiPoint3& kTarget = *(NiPoint3*)m_afTargetPosition;
        if (m_pOwningActor->m_kActionData.m_kWalkDestination.x != kTarget.x
            || m_pOwningActor->m_kActionData.m_kWalkDestination.y != kTarget.y
            || m_pOwningActor->m_kActionData.m_kWalkDestination.z != kTarget.z) {
            m_pOwningActor->m_kActionData.m_kWalkDestination = kTarget;
        }
        if (m_pOwningActor->GetAnimationController()->TurnToward(m_pOwningActor->GetReferencePosition(), &kTarget, 0)) {
            m_bMoving = false;
            m_pOwningActor->m_kActionData.m_cAIBehaviorState = -1;
        }
        if (m_bMoving) {
            m_pOwningActor->m_kActionData.m_cAIBehaviorState = 8;
            return false;
        }
    }
    return true;
}

void AIPackageWander::Finalize() {
    if (m_bFinalized) return;
    m_bFinalized = true;
    m_bMoving = false;
    if (m_pPath) {
        delete m_pPath;
        m_pPath = 0;
    }
    m_bUnknown4F = false;
    if (m_pOwningActor) {
        ActorAnimationController* pController = m_pOwningActor->GetAnimationController();
        if (pController) pController->StopTurning();
        m_pOwningActor->StopMoving();
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = 1;
    }
    m_bDone = true;
    m_fStartGameHour = 0.0f;
}
