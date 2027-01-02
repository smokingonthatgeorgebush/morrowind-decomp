// SpellEffectEvent: one frame of a magic effect that changes a value of its target.
#include <stdio.h>
#include <stdlib.h>
#include <game/growing_array.h>   // its declarations keep the compiler's load order
#include <game/world_controller.h>
#include <game/actor.h>
#include <game/alchemy.h>
#include <game/audio_controller.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/magic_effect.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/mobile_active.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/quaternion.h>
#include <game/reference.h>
#include <game/sound.h>
#include <game/spell_effects.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/vfx_manager.h>
#include <game/action_data_copy.h>   // its declarations keep the compiler's load order

void UpdateActiveMagicEffectIcons();   // 0x005e2480

// Whether an effect does nothing to its target; it then ends. Working name.
typedef bool (*ImmunityCheck)(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iEffectIndex);

const int EFFECT_ID_SLOW_FALL = 11;
const int EFFECT_ID_LOCK = 12;
const int EFFECT_ID_OPEN = 13;
const int EFFECT_ID_DAMAGE_HEALTH = 23;
const int EFFECT_ID_LIGHT = 41;
const int EFFECT_ID_BLIND = 47;
const int EFFECT_ID_SPELL_ABSORPTION = 67;
const int EFFECT_ID_REFLECT = 68;
const int EFFECT_ID_COMMAND_CREATURE = 118;
const int EFFECT_ID_COMMAND_HUMANOID = 119;
const int EFFECT_ID_CORPRUS = 132;
const int EFFECT_ID_VAMPIRISM = 133;

const signed char EFFECT_RANGE_TARGET = 2;

// These belong in game/game_setting_ids.h, but two more names there change the
// registers of SpellEffectOpen and BodyPart::CreateNode.
const int GMST_sMagicPCResisted = 0x5D8;
const int GMST_sMagicTargetResisted = 0x5D9;

// The states before and between those of game/spell_effects.h. Working names, as is
// WORKING_FORTIFY: it adds up what the effect has changed so far, ENDING_FORTIFY takes
// it back.
const int MAGIC_EFFECT_STATE_PRE_CAST = 0;
const int MAGIC_EFFECT_STATE_BEGINNING = 4;
const int MAGIC_EFFECT_STATE_WORKING = 5;
const int MAGIC_EFFECT_STATE_WORKING_FORTIFY = 8;
const int MAGIC_EFFECT_STATE_ENDING_FORTIFY = 9;

#define SHOWS_MAGIC_STATS() (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SHOW_MAGIC_STATS)
#define IS_GOD_MODE() (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_GOD_MODE)

// The buffer is asked for twice, as in the original.
#define PRINT_EFFECT(pcFormat, iEffectID) \
    if (SHOWS_MAGIC_STATS()) { \
        char* pcText = g_kThreadSafeStringBuffer.Get(); \
        sprintf(pcText, pcFormat, iEffectID); \
        UI_ConsoleLogResult(g_kThreadSafeStringBuffer.Get(), false); \
    }

#define PLAY_TARGET_SOUND(pSound) \
    if (pInstance->m_pTarget && pInstance->m_pTarget->m_kObjectType.Get() != OBJECT_TYPE_REFERENCE && pSource) { \
        ReportWarning("Spell '%s' adding sound '%s' for invalid target!", pSource->m_acMagicID, (pSound)->m_szID); \
    } \
    g_pDataHandler->AddSound(pSound, pInstance->m_pTarget, 0, \
        g_pWorldController->m_pAudioController->m_ucVolumeEffects * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250, 1.0f, false, 0);

static inline bool IsAboutZero(float f) { return f > 0.0f ? f < 0.001f : -f < 0.001f; }
static inline bool IsAboutEqual(float fFirst, float fSecond) {
    return fFirst > fSecond ? fFirst - fSecond < 0.001f : fSecond - fFirst < 0.001f;
}

static inline bool HidesEffects(Alchemy* pAlchemy) { return (pAlchemy->m_usFlags >> 1) & 1; }

static inline int RollMagnitude(Effect* pEffect) {
    float fRoll = (float)rand() * (pEffect->m_iMagnitudeMax - pEffect->m_iMagnitudeMin) * (1.0f / 32767.0f);
    return (int)fRoll + pEffect->m_iMagnitudeMin;
}

// Which of these a test goes through decides the order of its two calls, and with it
// the registers of the whole function.
static inline bool IsPlayer(MobileObject* pMobile) { return pMobile == g_pWorldController->GetMobilePlayer(); }
static inline bool IsPlayerReference(Reference* pReference) {
    return pReference->GetAttachedMobileObject() == g_pWorldController->GetMobilePlayer();
}
static inline bool IsCastByPlayer(Reference* pCaster) { return pCaster && IsPlayerReference(pCaster); }

// One frame of a magic effect on its target, for the effects that change a value: the
// resistance check and the hit visual and sound at the start, the change itself
// through AttributeSpellEffect, and undoing it at the end. bAppliedOnce effects change
// the value at the start and give it back at the end; the others change it every
// frame. True when the value changed. In god mode the player is only affected by
// their own magic. MWSE name.
bool SpellEffectEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex,
                      bool bIncreases, bool bAppliedOnce, void* pValue, const type_info& kType, int iResistAttribute,
                      void* pResistCheck) {   // 0x00518460
    bool bChanged = false;
    Effect* pEffects = pSource->m_kSourceCombo.GetSourceEffects();
    if (g_pDataHandler->GetNonDynamicData()->m_bIsSavingOrLoading) {
        switch (pEffects[iEffectIndex].m_sEffectID) {
        case EFFECT_ID_SLOW_FALL:
        case EFFECT_ID_LOCK:
        case EFFECT_ID_OPEN:
        case EFFECT_ID_LIGHT:
        case EFFECT_ID_BLIND:
        case EFFECT_ID_SPELL_ABSORPTION:
        case EFFECT_ID_REFLECT:
        case EFFECT_ID_COMMAND_CREATURE:
        case EFFECT_ID_COMMAND_HUMANOID:
        case EFFECT_ID_CORPRUS:
        case EFFECT_ID_VAMPIRISM:
            if (pInstance->m_iState == MAGIC_EFFECT_STATE_ENDING) break;
            PRINT_EFFECT("Modify Value: On Load/Save, effect %d", pEffects[iEffectIndex].m_sEffectID);
            return AttributeSpellEffect(pSource, bIncreases, pValue, kType, pInstance, 1.0f, iEffectIndex);
        }
    }
    MobileActor* pMobile;
    switch (pSource->m_kStateBlock.m_iState) {
    case MAGIC_EFFECT_STATE_PRE_CAST:
        goto done;
    case MAGIC_EFFECT_STATE_CAST:
        if (pEffects[iEffectIndex].m_cRangeType == EFFECT_RANGE_TARGET) goto done;
    }
    pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    switch (pInstance->m_iState) {
    case MAGIC_EFFECT_STATE_BEGINNING:
    case MAGIC_EFFECT_STATE_WORKING_FORTIFY: {
        if (pMobile && pMobile->IsActor()
            && (pMobile->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD
                || (!pMobile->IsActiveInline() && !g_pDataHandler->GetNonDynamicData()->m_bIsSavingOrLoading))) {
            pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
            pSource->RetireEffectsOnReference(pInstance->m_pTarget);
            break;
        }
        if (pResistCheck && ((ImmunityCheck)pResistCheck)(pSource, pInstance, iEffectIndex)) {
            pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
            break;
        }
        CheckResist(pSource, pInstance, iEffectIndex, iResistAttribute);
        if (IsAboutEqual(pInstance->m_fResistedPercent, 100.0f)) {
            if (IsPlayerReference(pInstance->m_pTarget)) {
                UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicPCResisted), 0, true);
            } else if (IsCastByPlayer(pSource->m_pCaster)) {
                UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicTargetResisted), 0, true);
            }
            pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
            if (pEffects[iEffectIndex].m_sEffectID == EFFECT_ID_CORPRUS) pSource->RetireEffectsOnReference(pInstance->m_pTarget);
            break;
        }
        Quaternion kRotation;
        kRotation = Quaternion::IDENTITY;
        if (pInstance->m_iState != MAGIC_EFFECT_STATE_WORKING_FORTIFY && pSource->m_pCaster && pSource->m_pCaster->m_spSceneNode) {
            kRotation.FromRotation(NODE_TRANSFORM(pSource->m_pCaster->m_spSceneNode)->GetLocalRotation());
        }
        Effect* pEffect = &pEffects[iEffectIndex];
        if (pInstance->m_iState != MAGIC_EFFECT_STATE_WORKING_FORTIFY) {
            pInstance->m_iState = pEffect->m_iDuration < 1 ? MAGIC_EFFECT_STATE_ENDING : MAGIC_EFFECT_STATE_WORKING;
            if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT
                && pSource->m_kSourceCombo.m_pEnchantment->m_ucCastType == ENCHANTMENT_CAST_CONSTANT) {
                pInstance->m_iState = MAGIC_EFFECT_STATE_WORKING;
            }
            if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL
                && pSource->m_kSourceCombo.m_pSpell->m_cCastType != SPELL_CAST_SPELL
                && pSource->m_kSourceCombo.m_pSpell->m_cCastType != SPELL_CAST_POWER) {
                pInstance->m_iState = MAGIC_EFFECT_STATE_WORKING;
            }
        }
        if (bAppliedOnce || pEffect->m_iDuration == 0) {
            if (pInstance->m_iState != MAGIC_EFFECT_STATE_WORKING_FORTIFY) pInstance->m_iMagnitude = RollMagnitude(pEffect);
            if (!(IsPlayerReference(pInstance->m_pTarget) && !IsCastByPlayer(pSource->m_pCaster)) || !IS_GOD_MODE()) {
                PRINT_EFFECT("Modify Value: SS_BEGIN, effect %d", pEffect->m_sEffectID);
                bChanged = AttributeSpellEffect(pSource, bIncreases, pValue, kType, pInstance, 1.0f, iEffectIndex);
            }
        }
        if (pInstance->m_iState != MAGIC_EFFECT_STATE_WORKING_FORTIFY) {
            if (pMobile && pMobile->IsActor() && !pMobile->IsDyingOrDeadAnim()) {
                ActiveMagicEffectIterator it =
                    pMobile->m_kActiveMagicEffects.FindBySerial(pSource->m_uiSerialNumber, iEffectIndex);
                (*it).m_usUnresistedMagnitude = (unsigned short)pInstance->m_iMagnitude;
            }
            if (!(pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ALCHEMY && HidesEffects(pSource->m_kSourceCombo.m_pAlchemy))) {
                bool bContinuous = (g_auiEffectFlags[pEffect->m_sEffectID] >> 5) & 1;
                if (bContinuous && pEffect->m_sEffectID == EFFECT_ID_DAMAGE_HEALTH && pMobile && pMobile->IsActor()
                    && pMobile->GetFlagWerewolf()) {
                    bContinuous = false;
                }
                if (IsAboutZero(pInstance->m_fTimeActive)) {
                    if (bContinuous
                        || (pInstance->m_pTarget && pInstance->m_pTarget->m_spSceneNode
                            && (pSource->m_kSourceCombo.m_ucSourceType != MAGIC_SOURCE_SPELL
                                || pSource->m_kSourceCombo.m_pSpell->m_cCastType == SPELL_CAST_POWER
                                || pSource->m_kSourceCombo.m_pSpell->m_cCastType == SPELL_CAST_SPELL))) {
                        if (!IsAboutEqual(pInstance->m_fResistedPercent, 100.0f)) {
                            MagicEffect* pMagicEffect = g_pDataHandler->GetNonDynamicData()->GetMagicEffect(pEffect->m_sEffectID);
                            bool bPlaySound = true;
                            if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT
                                && pSource->m_kSourceCombo.m_pEnchantment->m_ucCastType == ENCHANTMENT_CAST_CONSTANT
                                && (pInstance->m_pTarget && !IsPlayer(pInstance->m_pTarget->GetAttachedMobileObject()))) {
                                bPlaySound = false;
                            }
                            if (bPlaySound || bContinuous) {
                                pInstance->m_pVisual = PlaySpellVFX(pSource, 1.0f, NiPoint3::ZERO, pInstance->m_pTarget, 0,
                                    (Static*)pMagicEffect->GetHitEffect(), iEffectIndex, bContinuous);
                                if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT && pEffect->m_iDuration == 0) {
                                    pInstance->m_pVisual = 0;
                                }
                            }
                            if (!pInstance->m_pTarget->GetAttachedMobileObject()) {
                                BaseObject* pBase = pInstance->m_pTarget->GetBaseObject();
                                if (pBase->m_kObjectType.Get() != OBJECT_TYPE_CONTAINER || !((Actor*)pBase)->IsOrganic()) {
                                    g_pWorldController->m_pVFXManager->CreateForSource(pSource, pInstance->m_pTarget, 1.5f);
                                }
                            }
                            if (bPlaySound && pSource->GetSourceCombo()->m_pSpell->m_cCastType != SPELL_CAST_ABILITY) {
                                Sound* pSound = g_pDataHandler->GetNonDynamicData()->FindSound(pMagicEffect->GetHitSoundID());
                                if (pSound) {
                                    pSound->LoadBuffer(true);
                                    PLAY_TARGET_SOUND(pSound);
                                }
                            }
                        } else if (pSource->GetSourceCombo()->m_pSpell->m_cCastType != SPELL_CAST_ABILITY) {
                            Sound* pSound = g_pDataHandler->GetNonDynamicData()->GetMagicEffect(pEffect->m_sEffectID)->GetSpellFailureSound();
                            if (pSound) {
                                PLAY_TARGET_SOUND(pSound);
                            }
                        }
                        if (!bContinuous) pInstance->m_pVisual = 0;
                    }
                }
            }
        }
        pInstance->m_fTimeActive += fDeltaTime;
        break;
    }
    case MAGIC_EFFECT_STATE_WORKING: {
        if (!bAppliedOnce) {
            Effect* pEffect = &pEffects[iEffectIndex];
            pInstance->m_iMagnitude = RollMagnitude(pEffect);
            if (!(IsPlayer(pInstance->m_pTarget->GetAttachedMobileObject()) && !IsCastByPlayer(pSource->m_pCaster)) || !IS_GOD_MODE()) {
                PRINT_EFFECT("Modify Value: SS_WORKING, effect %d", pEffect->m_sEffectID);
                bChanged = AttributeSpellEffect(pSource, bIncreases, pValue, kType, pInstance, fDeltaTime, iEffectIndex);
            }
            if (pMobile && pMobile->IsActor() && !pMobile->IsDyingOrDeadAnim()) {
                ActiveMagicEffectIterator it =
                    pMobile->m_kActiveMagicEffects.FindBySerial(pSource->m_uiSerialNumber, iEffectIndex);
                (*it).m_usUnresistedMagnitude = (unsigned short)pInstance->m_iMagnitude;
            }
        }
        if (pMobile && pMobile->IsActor()
            && (pMobile->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD
                || (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL
                    && pSource->m_kSourceCombo.m_pSpell->m_cCastType != SPELL_CAST_SPELL
                    && pSource->m_kSourceCombo.m_pSpell->m_cCastType != SPELL_CAST_POWER
                    && !pMobile->IsActiveInline() && !g_pDataHandler->GetNonDynamicData()->m_bIsSavingOrLoading))) {
            pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
            pSource->RetireEffectsOnReference(pInstance->m_pTarget);
        }
        if ((pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT
             && pSource->m_kSourceCombo.m_pEnchantment->m_ucCastType != ENCHANTMENT_CAST_CONSTANT)
            || pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ALCHEMY
            || (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL
                && (pSource->m_kSourceCombo.m_pSpell->m_cCastType == SPELL_CAST_SPELL
                    || pSource->m_kSourceCombo.m_pSpell->m_cCastType == SPELL_CAST_POWER))) {
            if (IsAboutEqual(pInstance->m_fTimeActive, (float)pEffects[iEffectIndex].m_iDuration)
                || pInstance->m_fTimeActive > pEffects[iEffectIndex].m_iDuration) {
                pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
            }
        }
        if (pSource->m_kStateBlock.m_iState == MAGIC_EFFECT_STATE_ENDING) pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
        break;
    }
    case MAGIC_EFFECT_STATE_ENDING:
    case MAGIC_EFFECT_STATE_ENDING_FORTIFY: {
        // The caster's test is written out here: with IsCastByPlayer the function gets other
        // registers.
        if (bAppliedOnce
            && (!(IsPlayer(pInstance->m_pTarget->GetAttachedMobileObject())
                  && !(pSource->m_pCaster
                       && pSource->m_pCaster->GetAttachedMobileObject() == g_pWorldController->GetMobilePlayer()))
                || !IS_GOD_MODE())) {
            PRINT_EFFECT("Modify Value: SS_ENDING, effect %d", pEffects[iEffectIndex].m_sEffectID);
            bChanged = AttributeSpellEffect(pSource, !bIncreases, pValue, kType, pInstance, 1.0f, iEffectIndex);
        }
        if (pMobile && pMobile->IsActor()) {
            pMobile->m_kActiveMagicEffects.RemoveBySerial(pSource->m_uiSerialNumber, iEffectIndex);
            if (pMobile == g_pWorldController->GetMobilePlayer()) UpdateActiveMagicEffectIcons();
        }
        Effect* pEffect = &pEffects[iEffectIndex];
        if (!(pEffect->m_sEffectID == EFFECT_ID_DAMAGE_HEALTH && pMobile && pMobile->IsActor() && pMobile->GetFlagWerewolf())) {
            if (pInstance->m_pVisual && (g_auiEffectFlags[pEffect->m_sEffectID] & EFFECT_FLAG_CONTINUOUS_VFX)) {
                g_pWorldController->m_pVFXManager->Remove(pInstance->m_pVisual);
                pInstance->m_pVisual = 0;
            }
        }
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        break;
    }
    }
done:
    return bChanged;
}
