// MobileActor::UpdateHeldBreath.
#include <game/mobile.h>
#include <game/world_controller.h>

void UI_UpdateSwimFill(float fCurrent);   // 0x006300e0

void MobileActor::UpdateHeldBreath(float fDeltaTime) {
    if (IsDyingOrDeadAnim()) return;
    if (!GetFlagBit25()) return;
    // Out cold or knocked down it cannot hold its breath. The states are those
    // of IsKnockedDown and IsKnockedOut.
    unsigned char& ucState = m_kActionData.m_ucAnimStateAttack;
    unsigned char& ucGroup = m_kActionData.m_ucAnimGroupCurrentAction;
    if ((m_kFatigue.GetCurrent() < 0.0f || ucState == 14 || (ucState == 1 && ucGroup == 0x22) || ucState == 15
        || (ucState == 1 && ucGroup == 0x23)) && m_fHoldBreathTime > 0.0f) {
        m_fHoldBreathTime = -1.0f;
    }
    m_fHoldBreathTime -= fDeltaTime;
    if (m_cActorType == 2) UI_UpdateSwimFill(m_fHoldBreathTime);
    if (m_fHoldBreathTime < 0.0f) {
        float fDamage = g_pWorldController->GetFloatGameSetting(GMST_fSuffocationDamage) * fDeltaTime;
        ApplyHealthDamage(fDamage, false, false, false);
    }
}
