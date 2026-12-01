// TES3::MobileActor in combat: taking damage. A file of its own: the
// original calls MobileActor functions that VC6 would inline from
// mobile_actor.cpp (RetireMagic).
#include <game/audio_controller.h>
#include <game/data_handler.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStat;
extern UI_ID g_idMenuStat_health_fillbar;

bool FUN_0053b4c0(MobileActor* pMobile);   // the body should float (WaterImpact) on death

// The volume of a hit sound: the effects volume, louder with a harder swing.
static inline unsigned char HitSoundVolume(float fSwingVolume) {
    unsigned char ucVolume = (unsigned char)(g_pWorldController->m_pAudioController->m_ucVolumeMaster * g_pWorldController->m_pAudioController->m_ucVolumeEffects / 250);
    return (unsigned char)(ucVolume * fSwingVolume);
}

bool MobileActor::ApplyHealthDamage(float fDamage, bool bIsPlayerAttack, bool bScaleWithDifficulty, bool bDoNotChangeHealth) {
    bool bKilled = false;
    if (m_cActorType == 2 && (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 4)) return false;   // god mode
    if (!bDoNotChangeHealth) {
        if (bScaleWithDifficulty) {
            float fScale = 0.0f;
            if (m_cActorType == 2) {
                if (g_pWorldController->m_fDifficulty > 0.0f) {
                    fScale = g_pWorldController->GetFloatGameSetting(GMST_fDifficultyMult) * g_pWorldController->m_fDifficulty;
                } else {
                    fScale = 1.0f / g_pWorldController->GetFloatGameSetting(GMST_fDifficultyMult) * g_pWorldController->m_fDifficulty;
                }
            } else if (bIsPlayerAttack) {
                if (g_pWorldController->m_fDifficulty > 0.0f) {
                    fScale = -1.0f / g_pWorldController->GetFloatGameSetting(GMST_fDifficultyMult) * g_pWorldController->m_fDifficulty;
                } else {
                    fScale = -(g_pWorldController->GetFloatGameSetting(GMST_fDifficultyMult) * g_pWorldController->m_fDifficulty);
                }
            }
            fDamage = (fScale + 1.0f) * fDamage;
        }
        m_kHealth.ModCurrentWithCaps(-fDamage, true, false, false);
    }
    float fSwingVolume = m_kActionData.m_fAttackSwing * 0.02f + 0.98f;
    if (fDamage > 0.001f) {
        if (GetFlagCrittable()) {
            g_pDataHandler->AddSound(g_pWorldController->m_pSoundCriticalDamage, m_pReference, 0, HitSoundVolume(fSwingVolume), 1.0f, false, 0);
        } else if (GetFlagBit25() && m_fHoldBreathTime < 0.0f) {   // drowning
            if (!g_pDataHandler->GetSoundPlaying(g_pWorldController->m_pSoundDrowningDamage, m_pReference)) {
                g_pDataHandler->AddSound(g_pWorldController->m_pSoundDrowningDamage, m_pReference, 0, HitSoundVolume(fSwingVolume), 1.0f, false, 0);
            }
        } else {
            if (!g_pDataHandler->GetSoundPlaying(g_pWorldController->m_pSoundHealthDamage, m_pReference)) {
                g_pDataHandler->AddSound(g_pWorldController->m_pSoundHealthDamage, m_pReference, 0, HitSoundVolume(fSwingVolume), 1.0f, false, 0);
            }
        }
    }
    if (m_cActorType == 2 && !bIsPlayerAttack) g_pWorldController->FUN_004117d0(fDamage);
    if (m_kHealth.GetCurrent() <= 1.0f) {
        if (GetFlagBit25() && m_fHoldBreathTime < 0.0f &&
            !g_pDataHandler->GetSoundPlaying(g_pWorldController->m_pSoundDrown, m_pReference)) {
            g_pDataHandler->AddSound(g_pWorldController->m_pSoundDrown, m_pReference, 0, HitSoundVolume(fSwingVolume), 1.0f, false, 0);
        }
        if (FUN_0053b4c0(this)) WaterImpact(true);
        if (m_pActorAnimationController) m_pActorAnimationController->FUN_0053f120();
        m_kActionData.m_ucAnimStateAttack = 0x12;   // dying
        m_kHealth.SetCurrentCapped(0.0f, true);
        FUN_0052d360(0);
        PlayVoiceover(4);
        if (m_cActorType == 2) {
            RetireMagic();
            g_pWorldController->m_pMagicInstanceController->m_bFlagNoProcess = true;
        }
        if (m_pReference->m_pBaseObject->IsEssential()) {
            UI_ShowMessageBox(g_pWorldController->GetStringGameSetting(GMST_sKilledEssential), 0, true);
        }
        bKilled = true;
    }
    if (UI_FindMenu(g_idMenuStat) && m_cActorType == 2) {
        float fBase = m_kHealth.GetBase();
        float fCurrent = m_kHealth.GetCurrent();
        UI_UpdateFillBar(g_idMenuStat_health_fillbar, fCurrent, fBase);
    }
    if (m_cActorType != 2 && bIsPlayerAttack) FUN_005f73d0(&m_kHealth);
    return bKilled;
}
