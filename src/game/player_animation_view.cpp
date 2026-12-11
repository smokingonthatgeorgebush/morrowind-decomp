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

NiMatrix3* PlayerAnimationController::GetPlayerRotation(NiMatrix3* pResult) {
    if (!m_bAllowVerticalAirControl && g_pWorldController->m_bCollisionEnabled
        && !m_pMobileActor->GetMovementSwimming() && !m_pMobileActor->GetMovementBit(13)) {
        *pResult = m_kRotation;
        return pResult;
    }
    m_kRotation.Multiply(pResult, m_kUnknown70);
    return pResult;
}
