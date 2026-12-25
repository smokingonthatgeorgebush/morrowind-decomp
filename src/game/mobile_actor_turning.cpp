// TES3::MobileActor: turning on the spot.
#include <math.h>
#include <game/mobile.h>

#define RAD_TO_DEG 57.295776f
#define ABS(f) ((float)fabs(f))

// Turns by up to 15 degrees towards a facing in radians, the shorter way round.
// True once it needs no more turning.
bool MobileActor::TurnToFacing(float fFacing) {   // 0x0052f540
    bool bDone = true;
    if (IsDyingOrDeadAnim() || !IsNotKnockedDownOrOut()) return true;
    fFacing *= RAD_TO_DEG;
    float fTurn = fFacing - GetFacing() * RAD_TO_DEG;
    float fOtherWay;
    if (fTurn < 0.0f) fOtherWay = fTurn + 360.0f;
    else fOtherWay = -(360.0f - fTurn);
    float fDegrees = ABS(fTurn) > ABS(fOtherWay) ? fOtherWay : fTurn;
    if (ABS(fDegrees) > 1.0f) {
        if (fDegrees > 15.0f) {
            m_usMovementFlags |= 0x20;   // turning right
            MobileActor::SetFacing(GetFacingOffsetByDegrees(15.0f));
            bDone = false;
        } else if (fDegrees < -15.0f) {
            m_usMovementFlags |= 0x10;   // turning left
            MobileActor::SetFacing(GetFacingOffsetByDegrees(-15.0f));
            bDone = false;
        } else {
            MobileActor::SetFacing(GetFacingOffsetByDegrees(fDegrees));
            m_usMovementFlags &= ~0x30;
        }
    } else {
        m_usMovementFlags &= ~0x30;
    }
    return bDone;
}
