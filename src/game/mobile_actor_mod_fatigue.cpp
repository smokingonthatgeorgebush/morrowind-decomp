// MobileActor::ModFatigue, apart from its callers.
#include <game/mobile.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

// Changes the fatigue, which may drop below zero only if bCapped is not set,
// and knocks the actor out when none is left. Changes below 0.001 are ignored,
// and so are all of the player's with the fatigue cheat on.
void MobileActor::ModFatigue(float fDelta, bool bCapped) {   // 0x00527680
    if (fDelta > 0.0f) {
        if (fDelta < 0.001f) return;
    } else if (-fDelta < 0.001f) {
        return;
    }
    if (m_cActorType == 2 && (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_GOD_MODE)) return;
    m_kFatigue.ModCurrentWithCaps(fDelta, bCapped, false, false);
    if (!bCapped && m_kFatigue.GetCurrent() <= 0.0f && !IsDyingOrDeadAnim() && m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_KNOCKED_OUT
        && !(m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_READY && m_kActionData.m_ucAnimGroupCurrentAction == 0x23)) {
        unsigned char& ucState = m_kActionData.m_ucAnimStateAttack;
        ucState = ATTACK_STATE_KNOCKED_OUT;
        m_pReference->SetActionFlag(0x20);
        if (GetMovementBit(11)) {
            m_kActionData.m_cAIBehaviorState = 14;
            m_sGreetDuration = (short)g_pWorldController->GetGameSettingValue(GMST_iGreetDuration);
            if (m_cActorType == 2) {
                MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
                pPlayer->m_uiActorFlags |= 0x8000;
            }
        }
    } else if (m_sGreetDuration) {
        m_sGreetDuration = 0;
    }
    if (UI_FindMenu(g_idMenuStat) && m_cActorType == 2) {
        float fMax = m_kFatigue.GetBase();
        float fCurrent = m_kFatigue.GetCurrent();
        UI_UpdateFillBar(g_idMenuStat_fatigue_fillbar, fCurrent, fMax);
    }
}
