// MobileActor: turning, with the animation controller following.
#include <math.h>
#include <game/ai_behavior.h>
#include <game/mobile_active.h>
#include <game/ni_matrix.h>

void MobileActor::SetFacing(float fFacing) {
    MobileObject::SetFacing(fFacing);
    if (IsActiveInline() && !IsDyingOrDeadAnim() && m_pActorAnimationController)
        m_pActorAnimationController->VirtualSlot0C();
}

// NOT MATCHING YET (0x00524ca0): 116 bytes against 95. The original has
// GetRotation write straight into the caller's result; ours goes through a
// temporary. With an empty destructor on NiMatrix3 it writes in place, but VC6
// then also counts the constructed result on the stack (106 bytes).
NiMatrix3 MobileActor::GetOrientation() {
    if (IsActiveInline() && !IsDyingOrDeadAnim() && m_pActorAnimationController)
        return m_pActorAnimationController->GetRotation();
    return g_kDefaultOrientation;
}

#define DEG_TO_RAD 0.017453292f
#define ABS(f) ((float)fabs(f))

// Turns towards a point by up to 15 degrees a call. Once the actor faces it,
// it goes back to what it was doing before.
void MobileActor::TurnToPoint(NiPoint3* pPoint) {   // 0x005265a0
    float fDegrees = GetViewToPointWithFacing(GetFacing(), pPoint);
    if (ABS(fDegrees) > 1.0f) {
        m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_11;
        if (fDegrees > 15.0f) {
            m_usMovementFlags |= MOVEMENT_TURN_RIGHT;
            MobileActor::SetFacing(GetFacing() + 15.0f * DEG_TO_RAD);
        } else if (fDegrees < -15.0f) {
            m_usMovementFlags |= MOVEMENT_TURN_LEFT;
            MobileActor::SetFacing(GetFacing() - 15.0f * DEG_TO_RAD);
        } else {
            MobileActor::SetFacing(fDegrees * DEG_TO_RAD + GetFacing());
        }
    } else {
        m_usMovementFlags = m_usPrevMovementFlags;
        m_kActionData.m_cAIBehaviorState = m_cPrevAIBehaviourState;
    }
}

// The same turn, but without the turning animation. The dying and the dead
// don't turn, nor does an actor whose wait at +0xC4 isn't over.
void MobileActor::TurnToFace(NiPoint3* pPoint) {   // 0x00526db0
    if (IsDyingOrDeadAnim()) return;
    if (m_fUnknownC4 > 0.0f) return;
    float fDegrees = GetViewToPointWithFacing(GetFacing(), pPoint);
    if (ABS(fDegrees) > 1.0f) {
        if (fDegrees > 15.0f) {
            MobileActor::SetFacing(GetFacing() + 15.0f * DEG_TO_RAD);
        } else if (fDegrees < -15.0f) {
            MobileActor::SetFacing(GetFacing() - 15.0f * DEG_TO_RAD);
        } else {
            MobileActor::SetFacing(fDegrees * DEG_TO_RAD + GetFacing());
        }
    }
}

// NOT MATCHING YET (0x005268f0): 454 bytes against 451. Everything agrees but
// the last IsDyingOrDeadAnim, which the original calls and ours has inlined.
// Tried helpers of all sizes for the tests and the turns; they move the limit
// too far, to IsActive.
bool MobileActor::KeepFacing(NiPoint3* pPoint, float fMaxAngle) {
    bool bFacing = true;
    if (m_fUnknownC4 > 0.0f) return bFacing;
    if (IsDyingOrDeadAnim()) return true;
    float fDegrees = GetViewToPointWithFacing(GetFacing(), pPoint);
    float fOff = ABS(fDegrees);
    bool bTurn = false;
    if (GetPrevMovementBit(5) || GetPrevMovementBit(4) || fOff >= fMaxAngle) bTurn = true;   // was turning already
    if (fOff > 1.0f && bTurn) {
        if (fDegrees > 15.0f) {
            m_usMovementFlags |= MOVEMENT_TURN_RIGHT;
            MobileActor::SetFacing(GetFacing() + 15.0f * DEG_TO_RAD);
            bFacing = false;
        } else if (fDegrees < -15.0f) {
            m_usMovementFlags |= MOVEMENT_TURN_LEFT;
            MobileActor::SetFacing(GetFacing() - 15.0f * DEG_TO_RAD);
            bFacing = false;
        } else {
            MobileActor::SetFacing(fDegrees * DEG_TO_RAD + GetFacing());
        }
    }
    if (bFacing && (m_usMovementFlags & (MOVEMENT_TURN_LEFT | MOVEMENT_TURN_RIGHT))) {
        m_usMovementFlags &= ~(MOVEMENT_TURN_LEFT | MOVEMENT_TURN_RIGHT);
    }
    return bFacing;
}
