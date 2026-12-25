// TES3::MobileActor: getting fatigue back over time.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline float GetDeltaTime() { return g_pWorldController->m_fDeltaTime; }

void MobileActor::RecoverFatigue() {   // 0x005272c0
    if (IsDyingOrDeadAnim()) return;
    if (m_kFatigue.GetCurrent() < m_kFatigue.GetBase()) {
        float fAmount = g_pWorldController->GetFloatGameSetting(GMST_fFatigueReturnBase);
        float fEndurance = m_akAttributes[ATTRIBUTE_ENDURANCE].GetCurrent();
        float fPerSecond = g_pWorldController->GetFloatGameSetting(GMST_fFatigueReturnMult) * fEndurance + fAmount;
        fAmount = fPerSecond * GetDeltaTime();
        if (m_kFatigue.GetCurrent() + fAmount <= m_kFatigue.GetBase()) {
            m_kFatigue.ModCurrentWithCaps(fAmount, false, false, false);
        } else if (m_kFatigue.GetCurrent() < m_kFatigue.GetBase()) {
            m_kFatigue.SetCurrentToBase();
        }
        if (UI_FindMenu(g_idMenuStat) && m_cActorType == 2) {
            float fBase = m_kFatigue.GetBase();
            float fCurrent = m_kFatigue.GetCurrent();
            UI_UpdateFillBar(g_idMenuStat_fatigue_fillbar, fCurrent, fBase);
        }
    }
}
