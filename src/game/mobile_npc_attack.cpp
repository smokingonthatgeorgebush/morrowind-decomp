// MobileNPC: how hard it hits.
#include <game/actor.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/world_controller.h>

int MobileNPC::GetWeaponAttackMin() {
    if (m_kActionData.m_ucPhysicalAttackType) {
        if (!m_pReadiedWeapon) {
            if (GetFlagWerewolf()
                && ((GlobalVariable*)g_pWorldController->GetMobilePlayer()->m_pClawMultiplier)->GetFloatValue() != 0.0f) {
                float fClaw = ((GlobalVariable*)g_pWorldController->GetMobilePlayer()->m_pClawMultiplier)->GetFloatValue();
                return (int)(m_akSkills[26].GetCurrent() * g_pWorldController->GetFloatGameSetting(GMST_fMinHandToHandMult) * fClaw);
            }
            return (int)(m_akSkills[26].GetCurrent() * g_pWorldController->GetFloatGameSetting(GMST_fMinHandToHandMult));
        }
        int iType = m_kActionData.m_ucPhysicalAttackType;
        if (iType > 0 && iType <= 4) return MobileActor::GetWeaponAttackMin();
    }
    return 0;
}

int MobileNPC::GetWeaponAttackMax() {
    if (m_kActionData.m_ucPhysicalAttackType) {
        if (!m_pReadiedWeapon) {
            if (GetFlagWerewolf() && g_pWorldController->GetMobilePlayer()->m_pClawMultiplier) {
                float fClaw = ((GlobalVariable*)g_pWorldController->GetMobilePlayer()->m_pClawMultiplier)->GetFloatValue();
                return (int)(m_akSkills[26].GetCurrent() * g_pWorldController->GetFloatGameSetting(GMST_fMaxHandToHandMult) * fClaw);
            }
            return (int)(m_akSkills[26].GetCurrent() * g_pWorldController->GetFloatGameSetting(GMST_fMaxHandToHandMult));
        }
        int iType = m_kActionData.m_ucPhysicalAttackType;
        if (iType > 0 && iType <= 4) return MobileActor::GetWeaponAttackMax();
    }
    return 0;
}

int MobileNPC::ModInstanceDisposition(int iDelta) {
    return m_pNPCInstance->ModDisposition(iDelta);
}
