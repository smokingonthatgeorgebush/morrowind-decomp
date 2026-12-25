// TES3::MobilePlayer: jail, recall and the spell effects that change what the
// player sees.
#include <game/cell.h>
#include <game/statistic.h>
#include <game/skill.h>
#include <game/class.h>
#include <game/audio_controller.h>
#include <game/world_controller.h>
#include <game/tes3_file.h>
#include <game/string_buffer.h>
#include <game/magic_instance.h>
#include <stdio.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/player_bounty.h>
#include <game/ui.h>
#include <game/object_type.h>
#include <ni/NiPoint3.h>

// TES3::cellChange takes its two points by value.
class PointArgument {
public:
    PointArgument(const NiPoint3& kPoint);   // 0x0040a7e0
    float x, y, z;
};
void CellChange(PointArgument kPosition, PointArgument kOrientation, Cell* pCell, int iUnknown);   // 0x0045cef0

void MobilePlayer::UpdateHealthState() {
    bool bDead = (m_uiActorFlags >> 15) & 1;
    if (bDead) {
        FUN_00521ce0();
    } else if (m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_CORPSE_FALLING) {
        UpdateCorpseFalling();
    }
}

void MobilePlayer::ServeJailTime(int iDays) {
    g_pDataHandler->FUN_0048f900();
    if (!iDays) iDays = 1;
    UpdateCrimeGoldGlobals();
    m_bInJail = true;
    m_pBounty->SetBountyValue(0);
    UI_UpdateStatsPane();
    m_iRestHoursRemaining = iDays * 24;
    EndCombatWithPlayer();
}

bool MobilePlayer::RecallToMarkLocation() {
    if (!m_pMarkLocation) return false;
    NiPoint3 kOrientation = NiPoint3::ZERO;
    kOrientation.z = m_pMarkLocation->m_fFacing;
    CellChange(m_pMarkLocation->m_kPosition, kOrientation, m_pMarkLocation->m_pCell, 0);
    return true;
}

void MobilePlayer::SetNightEye(float fNightEye) {
    m_fNightEye = fNightEye >= 0.0f ? fNightEye : 0.0f;
    if (m_fNightEye > 1.0f) m_fNightEye = 1.0f;
    if (g_pDataHandler->GetCurrentCell()->IsInterior()) {
        g_pDataHandler->UpdateInteriorLighting(g_pDataHandler->GetCurrentCell());
    }
}

void MobilePlayer::SetDetectionDistance(int iType, int iDistance) {
    switch (iType) {
    case OBJECT_TYPE_ENCHANTMENT:
        m_iDetectEnchantmentDistance = iDistance > 0 ? iDistance : 0;
        break;
    case OBJECT_TYPE_LOCKPICK:
        m_iDetectKeyDistance = iDistance > 0 ? iDistance : 0;
        break;
    case OBJECT_TYPE_CREATURE:
    case OBJECT_TYPE_NPC:
        m_iDetectAnimalDistance = iDistance > 0 ? iDistance : 0;
        break;
    }
}

// Combat ends for the player only: the others forget the player as a target.
void MobilePlayer::StopPlayerCombat() {
    bool bDead = (m_uiActorFlags >> 15) & 1;
    if (bDead) {
        StopCombat(false);
        return;
    }
    bool bInCombat = (m_uiActorFlags >> 16) & 1;
    m_cUnknown224 = -1;
    if (bInCombat) {
        m_kActionData.SetTarget(0, 0);
        if (GetTargetActorList()->m_uiCount) {
            IteratedList::Node* pCursor = GetTargetActorList()->m_pCursor;
            for (IteratedList::Node* p = GetTargetActorList()->GetFirst(); p; p = GetTargetActorList()->GetNext()) {
                MobileActor* pTarget = (MobileActor*)p->m_pData;
                if (pTarget && pTarget->GetTargetActorList()->Contains(this)) {
                    pTarget->GetTargetActorList()->RemoveData(this);
                }
            }
            GetTargetActorList()->m_pCursor = pCursor;
            GetTargetActorList()->RemoveAll();
        }
        m_uiActorFlags &= ~0x10000;
    }
}

void MobilePlayer::OnDeath() {
    UI_CloseSwimFillBar();
    g_pWorldController->PlayEventMusic("Data Files/Music/Special/MW_Death.mp3", true);
    m_kHealth.SetCurrentCapped(0.0f, true);
    float fBase = m_kHealth.GetBase();
    float fCurrent = m_kHealth.GetCurrent();
    UI_UpdateFillBar(g_idMenuStat_health_fillbar, fCurrent, fBase);
    MobileActor::OnDeath();
    g_pWorldController->m_pMagicInstanceController->m_bFlagNoProcess = true;
    g_pDataHandler->FUN_0048f900();
    TES3File* pLastGame = g_pDataHandler->m_pNonDynamicData->m_pLastLoadedOrSavedGame;
    if (pLastGame) {
        char* pcMessage = g_kThreadSafeStringBuffer.Get();
        char* pcName = g_kThreadSafeStringBuffer.GetSecondary();
        strcpy(pcName, pLastGame->m_szDescription);
        sprintf(pcMessage, (const char*)g_pWorldController->GetGameSettingValue(0x262), pcName);
        UI_ShowQuestionBox(pcMessage, (const char*)g_pWorldController->GetGameSettingValue(0x44),
            (const char*)g_pWorldController->GetGameSettingValue(0x45), 0);
        Element* pMessage = UI_FindMenu(g_idMenuMessage);
        pMessage->SetProperty((Property)(unsigned short)g_idMenuMessage_on_result, (int)UI_OnDeathMessageAnswer, 0x20);
    } else {
        UI_RequestMenuModeOn(g_idMenuOptions);
        UI_OpenGameMenu(0);
    }
}

// NOT MATCHING YET (0x0056bbe0): 1 byte short; only the specialization
// update differs. The original loads the specialization index into ebx
// before the game setting call and then does add eax,[array]; store eax.
// Ours either takes the element's address first (lea) or loads it into ecx
// and adds eax. Tried: +=, a local index, the call first or last in the sum,
// a temporary for the bonus, a pointer to the element, the index read twice,
// and an inline add helper (with the value, array and index in each argument
// order), and the sum written out as bonus + element, with and without a
// local index or bonus.
void MobilePlayer::ProgressSkillLevelIfRequirementsMet(int iSkill) {
    int* piSkills = m_pNPCInstance->GetClass()->m_aiSkills;
    float fProgress = m_afSkillProgress[iSkill];
    Skill* pSkill = g_pDataHandler->m_pNonDynamicData->GetSkill(iSkill);
    int iAttribute = pSkill->m_iGoverningAttribute;
    if ((int)fProgress < (int)GetSkillProgressRequirement(iSkill)) return;
    if (GetSkillStatistic(iSkill)->GetBase() >= 100.0f) return;
    GetSkillStatistic(iSkill)->ModSkillCapped(1.0f, true, true);
    m_afSkillProgress[iSkill] = 0.0f;
    for (int i = 0; i < 5; i++, piSkills += 2) {
        if (iSkill == piSkills[1]) {
            m_iLevelUpProgress += g_pWorldController->GetGameSettingValue(0x441);
            m_aiLevelupPerAttributeCount[iAttribute] += g_pWorldController->GetGameSettingValue(0x443);
            goto specialization;
        }
        if (iSkill == piSkills[0]) {
            m_iLevelUpProgress += g_pWorldController->GetGameSettingValue(0x442);
            m_aiLevelupPerAttributeCount[iAttribute] += g_pWorldController->GetGameSettingValue(0x444);
            goto specialization;
        }
    }
    m_aiLevelupPerAttributeCount[iAttribute] += g_pWorldController->GetGameSettingValue(0x445);
specialization:
    m_aiLevelupPerSpecialization[pSkill->m_iSpecialization] += g_pWorldController->GetGameSettingValue(0x446);
    ShowSkillRaisedNotification(iSkill, 0);
    AudioController* pAudio = g_pWorldController->m_pAudioController;
    g_pDataHandler->AddSoundById("skillraise", 0, 0, pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250, 1.0f, 0);
    UI_UpdateStatsPane();
    if (m_iLevelUpProgress >= g_pWorldController->GetGameSettingValue(0x440)) {
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x2AA), 0, true);
    }
}
