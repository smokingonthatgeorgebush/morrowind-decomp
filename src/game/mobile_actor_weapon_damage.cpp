// MobileActor: the readied weapon's damage range for the current attack,
// and fatigue damage from hand-to-hand hits.
#include <game/audio_controller.h>
#include <game/animation_data.h>
#include <game/combat_session.h>
#include <game/data_handler.h>
#include <game/game_setting.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/weapon.h>
#include <game/world_controller.h>
#include <game/util.h>

int MobileActor::GetWeaponAttackMin() {
    if (m_pReadiedWeapon) {
        switch (m_kActionData.m_ucPhysicalAttackType) {
        case 1:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucSlashMin;
        case 3:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucThrustMin;
        case 2:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMin;
        case 4:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMin;
        }
    }
    return 0;
}

int MobileActor::GetWeaponAttackMax() {
    if (m_pReadiedWeapon) {
        switch (m_kActionData.m_ucPhysicalAttackType) {
        case 1:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucSlashMax;
        case 3:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucThrustMax;
        case 2:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMax;
        case 4:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMax;
        }
    }
    return 0;
}

// NOT MATCHING YET (0x005581b0): same size, but the original gives the
// volume's int-to-float temporary its own stack slot (push ecx; [esp+0x14])
// and pushes edi only after the early return, where ours puts the temporary
// in the dead fDamage argument slot; every offset after that differs. The
// same split as MobileActor::OnActivatorCollision. Tried: inline scaling
// helpers (int, unsigned char and float forms), an effects-volume inline,
// an int-to-float inline, and an int, unsigned char or float local.
float MobileActor::ApplyFatigueDamage(float fDamage, float fSwing, bool bAlwaysPlayHitVoice) {
    if (IsDyingOrDeadAnim() || fDamage <= 0.001f) {
        if (bAlwaysPlayHitVoice) PlayVoiceover(4);
        return 0.0f;
    }
    if (fDamage * 0.5f > 0.0f) {
        fSwing = fSwing * 0.02f + 0.98f;
    } else {
        fSwing = 1.0f;
    }
    WorldController* pController = g_pWorldController;
    if (TES3_Rand(0) & 1) {
        AudioController* pAudio = pController->m_pAudioController;
        g_pDataHandler->AddSound(pController->m_pSoundHandToHandHit, m_pReference, 0,
            (int)((unsigned char)(pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250) * fSwing), 1.0f, false, 0);
    } else {
        AudioController* pAudio = pController->m_pAudioController;
        g_pDataHandler->AddSound(pController->m_pSoundHandToHandHit2, m_pReference, 0,
            (int)((unsigned char)(pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250) * fSwing), 1.0f, false, 0);
    }
    ModFatigue(-fSwing, false);
    if (fSwing > 0.0f && IsNotKnockedDownOrOut()) {
        if ((unsigned char)GetAnimationAttachment()->m_acCurrentAnimGroup[0] < 0x13
            || (unsigned char)GetAnimationAttachment()->m_acCurrentAnimGroup[0] > 0x1A) {
            if (bAlwaysPlayHitVoice || TES3_Rand(0) % 100 < g_pWorldController->GetGameSettingValue(GMST_iVoiceHitOdds)) PlayVoiceover(4);
            if (m_cActorType == 0) {
                switch (m_kActionData.m_ucAnimStateAttack) {
                case 2: case 3: case 4: case 5: case 6: case 7: case 10: case 11: case 16:
                    return fSwing;
                }
            }
            m_kActionData.m_ucAnimGroupStunEffect = 0x22;
        }
    }
    return fSwing;
}

// Whether any of the spell's effects is cast on a target.
static inline bool HasTargetEffect(Spell* pSpell) {
    for (int i = 0; i < 8; i++) {
        if (pSpell->m_akEffects[i].m_cRangeType == 2 && pSpell->m_akEffects[i].m_sEffectID != -1) return true;
    }
    return false;
}

// NOT MATCHING YET (0x005584c0): 401 bytes against 404. Everything matches
// except the ammunition multiply: after fmul [ammo+0x60] the original leaves
// a dead add eax,0x54 (the ammunition's &m_fWeight) and holds the ammunition
// in eax (ours edx). Tried: reusing pWeapon, an EquipmentStack local, and
// a Weapon local with the product reversed, and a WeaponStats pointer for
// either or both weapons (tested for null it is 406 bytes). Keeping fReach live on the x87
// stack (no early returns in the weapon branch) and the inline
// HasTargetEffect fixed the rest.
float MobileActor::GetAttackReach() {
    float fReach = 1.0f;
    int iAction = 0;
    if (m_cActorType != 2 && m_pCombatSession) iAction = ((CombatSession*)m_pCombatSession)->m_iSelectedAction;
    bool bArmed = (m_pReadiedWeapon && m_pReadiedWeapon->m_pObject) || m_kCurrentSpell.m_pSpell;
    if (!bArmed && iAction != 5) {
        fReach = g_pWorldController->GetFloatGameSetting(GMST_fHandToHandReach);
        if (fReach == 0.0f) fReach = 1.0f;
        return fReach;
    }
    if (iAction == 5) {
        float fSpeed = 1.0f;
        Spell* pSpell = m_kCurrentSpell.m_pSpell;
        if (pSpell) {
            if (HasTargetEffect(pSpell)) {
                for (unsigned short j = 0; j < 8; j++) {
                    fSpeed = g_pDataHandler->GetNonDynamicData()->GetMagicEffect(pSpell->m_akEffects[j].m_sEffectID)->m_fSpeed;
                    if (fSpeed != 0.0f) break;
                }
            }
        }
        float fMaxSpeed = g_pWorldController->GetFloatGameSetting(GMST_fTargetSpellMaxSpeed);
        if (fMaxSpeed < 1000.0f) fMaxSpeed = 1000.0f;
        fReach = fMaxSpeed * fSpeed;
    } else if (m_pReadiedWeapon && m_pReadiedWeapon->m_pObject) {
        Weapon* pWeapon = (Weapon*)m_pReadiedWeapon->m_pObject;
        if (pWeapon->m_cWeaponType >= 9) {
            fReach = g_pWorldController->GetFloatGameSetting(GMST_fProjectileMaxSpeed);
            if (fReach < 1000.0f) fReach = 1000.0f;
            if (m_pReadiedAmmo) fReach *= ((Weapon*)m_pReadiedAmmo->m_pObject)->m_fSpeed;
        } else {
            float fWeaponReach = pWeapon->m_fReach;
            if (fWeaponReach > 1.0f) fReach = fWeaponReach;
        }
    }
    if (fReach <= 0.0f) fReach = 1.0f;
    return fReach;
}
