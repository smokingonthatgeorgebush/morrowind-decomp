// TES3::MobileActor: undoing a move that ended somewhere impossible.
#include <game/mobile.h>
#include <game/reference.h>

// The last places the player stood, as a ring: the count of all of them, the
// newest at count % 30. Working names.
extern NiPoint3 g_akPlayerPositions[30];           // 0x007cf3f0
extern unsigned int g_uiPlayerPositionCount;       // 0x007cf638
extern unsigned short g_usPlayerStepBackCount;     // 0x007cf63c: in a row

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return kFirst.x == kSecond.x && kFirst.y == kSecond.y && kFirst.z == kSecond.z;
}

// Goes back to the last good position and stops. When that does not get the
// player anywhere, the next call goes back one further.
void MobileActor::StepBack() {   // 0x005231e0
    if (m_cActorType == 2 && g_uiPlayerPositionCount > 0) {
        NiPoint3 kOldPosition;
        kOldPosition = m_pReference->m_kPosition;
        SetFootPoint(g_akPlayerPositions[g_uiPlayerPositionCount % 30]);
        if (IsSamePoint(g_akPlayerPositions[g_uiPlayerPositionCount % 30], kOldPosition) || g_usPlayerStepBackCount > 50) {
            g_uiPlayerPositionCount--;
            g_usPlayerStepBackCount = 0;
        }
    } else {
        SetFootPoint(m_kLastGoodPosition);
    }
    SetInstantVelocity(NiPoint3::ZERO);
    SetConstantVelocity(NiPoint3::ZERO);
    m_fThisFrameDistanceMoved = 0.0f;
    *(NiPoint3*)m_afThisFrameDeltaPosition = NiPoint3::ZERO;
    if (GetMovementBit(14)) JumpingFalling(false);
    if (GetMovementBit(12)) SetJumping(false);
}
