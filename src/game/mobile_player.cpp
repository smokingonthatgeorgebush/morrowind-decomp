// TES3::MobilePlayer: the vanity camera, the bounty, skill progress and
// resting.
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/water_controller.h>

// Leaving vanity mode resets the inactivity timer that starts it.
void MobilePlayer::SetVanityState(int iState) {
    if (m_pPlayerAnimationController) {
        if (!iState) m_iInactivityTime = iState;
        m_pPlayerAnimationController->FUN_00542530(iState);
    }
}

int MobilePlayer::GetVanityState() {
    if (!m_pPlayerAnimationController) return 0;
    return m_pPlayerAnimationController->m_iVanityCameraEnabled;
}

int MobilePlayer::GetBounty() { return m_pBounty->FUN_00532df0("bounty"); }

void MobilePlayer::SetBounty(int iValue) {
    m_pBounty->FUN_0055bd90(iValue);
    UI_UpdateStatsPane();
}

void MobilePlayer::ModBounty(int iDelta) {
    m_pBounty->FUN_0055bbd0(iDelta);
    UI_UpdateStatsPane();
}

// Not while the player is a werewolf.
void MobilePlayer::ExerciseSkill(int iSkill, float fProgress) {
    bool bWerewolf = (m_uiActorFlags >> 10) & 1;
    if (!bWerewolf) {
        m_afSkillProgress[iSkill] += fProgress;
        if (m_afSkillProgress[iSkill] < 0.0f) m_afSkillProgress[iSkill] = 0.0f;
        ProgressSkillLevelIfRequirementsMet(iSkill);
    }
}

void MobilePlayer::WakeUp() {
    m_iRestHoursRemaining = 0;
    m_bSleeping = false;
    m_bWaiting = false;
    m_cUnknown5BA = 0;
    g_pDataHandler->m_pWaterController->FUN_0051e150();
}
