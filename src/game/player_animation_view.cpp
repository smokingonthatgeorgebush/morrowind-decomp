// PlayerAnimationController: the camera mode and the body's rotation.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/world_controller.h>

// Entering vanity mode remembers the view; leaving it restores that.
void PlayerAnimationController::SetVanityCameraState(int iState) {
    if (iState) m_bUnknownF0 = m_bIs3rdPerson;
    else m_ucSwitchPOVMode = !m_bUnknownF0;
    m_iVanityCameraEnabled = iState;
}

// NOT MATCHING YET (0x00543a40): the original builds the product straight into
// the result; ours goes through a temporary (117 bytes against 96).
NiMatrix3 PlayerAnimationController::GetPlayerRotation() {
    if (!m_bAllowVerticalAirControl && g_pWorldController->m_bCollisionEnabled
        && !m_pMobileActor->GetMovementSwimming() && !m_pMobileActor->GetMovementBit(13))
        return m_kRotation;
    return m_kRotation * m_kUnknown70;
}
