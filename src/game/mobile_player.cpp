// TES3::MobilePlayer: the vanity camera, the bounty, skill progress and
// resting.
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/dialogue.h>
#include <game/world_controller.h>
#include <game/skill.h>
#include <game/class.h>
#include <game/mobile.h>
#include <game/player_bounty.h>
#include <game/ui.h>
#include <game/water_controller.h>

bool MobilePlayer::Is3rdPerson() {
    if (!m_pPlayerAnimationController) return false;
    return m_pPlayerAnimationController->m_bIs3rdPerson;
}

// Leaving vanity mode resets the inactivity timer that starts it.
void MobilePlayer::SetVanityState(int iState) {
    if (m_pPlayerAnimationController) {
        if (!iState) m_iInactivityTime = iState;
        m_pPlayerAnimationController->SetVanityCameraState(iState);
    }
}

int MobilePlayer::GetVanityState() {
    if (!m_pPlayerAnimationController) return 0;
    return m_pPlayerAnimationController->m_iVanityCameraEnabled;
}

int MobilePlayer::GetBounty() { return m_pBounty->GetValueByName("bounty"); }

void MobilePlayer::SetBounty(int iValue) {
    m_pBounty->SetBountyValue(iValue);
    UI_UpdateStatsPane();
}

void MobilePlayer::ModBounty(int iDelta) {
    m_pBounty->ModBountyValue(iDelta);
    UI_UpdateStatsPane();
}

// Not while the player is a werewolf.
void MobilePlayer::AddTopic(Dialogue* pTopic) {
    int iIndex = 0;
    Dialogue* pPrev = 0;
    for (IteratedList::Node* p = m_pDialogueList->GetFirst(); p; p = m_pDialogueList->GetNext()) {
        Dialogue* pCurrent = (Dialogue*)p->m_pData;
        if (pCurrent == pTopic) return;
        if (pPrev == 0) {
            if (Dialogue_SortsAfter(pCurrent, pTopic, 0)) {
                m_pDialogueList->InsertAt(pTopic, iIndex);
                return;
            }
        } else if (!Dialogue_SortsAfter(pPrev, pTopic, 0) && Dialogue_SortsAfter(pCurrent, pTopic, 0)) {
            m_pDialogueList->InsertAt(pTopic, iIndex);
            return;
        }
        pPrev = pCurrent;
        iIndex++;
    }
    m_pDialogueList->AddTail(pTopic);
}

float MobilePlayer::GetSkillProgressRequirement(int iSkill) {
    float fRequirement = m_akSkills[iSkill].GetBase() + 1.0f;
    if (m_akSkills[iSkill].GetSkillType() == 0) fRequirement *= g_pWorldController->GetFloatGameSetting(GMST_fMajorSkillBonus);
    else if (m_akSkills[iSkill].GetSkillType() == 2) fRequirement *= g_pWorldController->GetFloatGameSetting(GMST_fMiscSkillBonus);
    else fRequirement *= g_pWorldController->GetFloatGameSetting(GMST_fMinorSkillBonus);
    int iSpecialization = g_pDataHandler->m_pNonDynamicData->GetSkill(iSkill)->m_iSpecialization;
    if (iSpecialization == m_pNPCInstance->GetClass()->m_iSpecialization) {
        return fRequirement * g_pWorldController->GetFloatGameSetting(GMST_fSpecialSkillBonus);
    }
    return fRequirement;
}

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
    g_pDataHandler->m_pWaterController->OnPlayerWakeUp();
}
