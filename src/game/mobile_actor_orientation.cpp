// MobileActor: turning, with the animation controller following.
#include <game/mobile_active.h>
#include <game/ni_matrix.h>

// NOT MATCHING YET (0x00524c50): register choice in the inlined active test.
void MobileActor::SetFacing(float fFacing) {
    MobileObject::SetFacing(fFacing);
    if (IsActiveInline() && !IsDyingOrDeadAnim() && m_pActorAnimationController)
        m_pActorAnimationController->VirtualSlot0C();
}

// NOT MATCHING YET (0x00524ca0): the same active test, and 21 bytes longer.
NiMatrix3 MobileActor::GetOrientation() {
    if (IsActiveInline() && !IsDyingOrDeadAnim() && m_pActorAnimationController)
        return m_pActorAnimationController->GetRotation();
    return g_kDefaultOrientation;
}
