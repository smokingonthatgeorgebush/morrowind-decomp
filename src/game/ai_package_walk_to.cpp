// TES3::AIPackage: how travelling and escorting actors walk to their target.
// Both return true once there, or with nowhere to go (FLT_MAX in x).
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/combat_session.h>
#include <game/mobile.h>

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return (int)kFirst.x == (int)kSecond.x && (int)kFirst.y == (int)kSecond.y && (int)kFirst.z == (int)kSecond.z;
}

static inline bool IsInDestinationCell(AIPackage* pPackage) {
    Cell* pCell = pPackage->m_pDestinationCell;
    return !pCell || pPackage->m_pOwningActor->GetCell() == pCell;
}

float __cdecl GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70

// The package is done at the last point, the destination.
bool AIPackageTravel::WalkToTarget() {   // 0x00534740
    if (*(int*)&m_kTargetPosition.x == 0x7F7FFFFF) {
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        m_bMoving = false;
    } else {
        NiPoint3& kTarget = m_kTargetPosition;
        if (m_pOwningActor->m_kActionData.m_kWalkDestination.x != kTarget.x
            || m_pOwningActor->m_kActionData.m_kWalkDestination.y != kTarget.y
            || m_pOwningActor->m_kActionData.m_kWalkDestination.z != kTarget.z) {
            m_pOwningActor->m_kActionData.m_kWalkDestination = kTarget;
        }
        NiPoint3& kEnd = m_kStayPoint;
        bool bLast = false;
        if ((int)kEnd.x == (int)kTarget.x && (int)kEnd.y == (int)kTarget.y && (int)kEnd.z == (int)kTarget.z) bLast = true;
        bool bFarFromEnd = true;
        NiPoint3 kPosition = *m_pOwningActor->GetReferencePosition();
        if (bLast || GetDistance(&kPosition, &kEnd) < 384.0f) bFarFromEnd = false;
        if (m_pOwningActor->GetAnimationController()->TurnToward(&kPosition, &kTarget, bFarFromEnd)) {
            m_bMoving = false;
            if (bLast) {
                m_pOwningActor->ClearMovementFlags();
                m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
                m_bDone = true;
            }
        }
        if (m_bMoving) {
            if (m_pOwningActor->WalkTo(&kTarget)) {
                m_bMoving = false;
                if (bLast) {
                    m_pOwningActor->ClearMovementFlags();
                    m_bDone = true;
                }
                m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
                return true;
            }
            if (!m_pOwningActor->TurnTowards(&kTarget, 15.0f, false)) return false;
            m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_WALK;
            return false;
        }
    }
    return true;
}

// Waits while the escorted actor is more than 384 units behind, and goes on
// once it is within 192.
bool AIPackageEscort::WalkToTarget() {   // 0x00534b40
    float fBehind = GetDistanceToActorBounds(m_pOwningActor, m_pTargetActor, 1);
    if (fBehind > 384.0f) {
        m_pOwningActor->GetAnimationController()->PlayIdle(2, true);
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_WAIT;
        return false;
    }
    m_pOwningActor->GetAnimationController()->StopTurning();
    if (*(int*)&m_kTargetPosition.x == 0x7F7FFFFF) {
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        m_bMoving = false;
    } else {
        NiPoint3& kTarget = m_kTargetPosition;
        if (m_pOwningActor->m_kActionData.m_kWalkDestination.x != kTarget.x
            || m_pOwningActor->m_kActionData.m_kWalkDestination.y != kTarget.y
            || m_pOwningActor->m_kActionData.m_kWalkDestination.z != kTarget.z) {
            m_pOwningActor->m_kActionData.m_kWalkDestination = kTarget;
        }
        bool bMoreToGo = true;
        if (IsSamePoint(m_kStayPoint, kTarget) && IsInDestinationCell(this)) bMoreToGo = false;
        if (m_pOwningActor->GetAnimationController()->TurnToward(m_pOwningActor->GetReferencePosition(), &kTarget, bMoreToGo)) {
            m_bMoving = false;
            if (!bMoreToGo) {
                m_pOwningActor->ClearMovementFlags();
                m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
                m_bDone = true;
            }
        }
        if (m_bMoving) {
            if (m_pOwningActor->WalkTo(&kTarget)) {
                m_bMoving = false;
                if (!bMoreToGo) {
                    m_pOwningActor->ClearMovementFlags();
                    m_bDone = true;
                }
                m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
                return true;
            }
            if (!m_pOwningActor->TurnTowards(&kTarget, 15.0f, false)) return false;
            if (m_pOwningActor->m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_WAIT || fBehind < 192.0f) {
                m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_WALK;
            }
            return false;
        }
    }
    return true;
}
