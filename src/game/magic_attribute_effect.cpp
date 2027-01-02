// AttributeSpellEffect: a magic effect changing one of the values of its target.
#include <stdio.h>
#include <typeinfo.h>
// With this header first among the game headers, VC6 looks up the target
// before the player in the health bar comparisons.
#include <game/growing_array.h>   // its declarations keep the compiler's load order
#include <game/world_controller.h>
#include <game/alchemy.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/spell_effects.h>
#include <game/statistic.h>
#include <game/string_buffer.h>
#include <game/ui.h>

void UI_PrintConsoleLine(const char* pcText, bool bDefaultColour);   // 0x005b2c20

const int EFFECT_ID_DRAIN_ATTRIBUTE = 17;
const int EFFECT_ID_DRAIN_HEALTH = 18;
const int EFFECT_ID_DRAIN_MAGICKA = 19;
const int EFFECT_ID_DRAIN_FATIGUE = 20;
const int EFFECT_ID_DRAIN_SKILL = 21;
const int EFFECT_ID_RESTORE_ATTRIBUTE = 74;
const int EFFECT_ID_RESTORE_HEALTH = 75;
const int EFFECT_ID_RESTORE_MAGICKA = 76;
const int EFFECT_ID_RESTORE_FATIGUE = 77;
const int EFFECT_ID_RESTORE_SKILL = 78;

// Working names: 8 adds up what the effect has changed so far, 9 takes it back.
const int MAGIC_EFFECT_STATE_WORKING_FORTIFY = 8;
const int MAGIC_EFFECT_STATE_ENDING_FORTIFY = 9;

#define SHOWS_MAGIC_STATS() (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SHOW_MAGIC_STATS)
#define EFFECT_FLAGS (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID])
#define APPLIED_ONCE ((EFFECT_FLAGS >> 12) & 1)

static inline bool IsAboutZero(float f) { return f > 0.0f ? f < 0.001f : -f < 0.001f; }

// Applies one frame of a magic effect to the value at pValue, whose type is kType: a
// Statistic, a pair of Statistic* (Absorb: the target's and the caster's), a Skill,
// an int or a float. True when the value changed. MWSE name.
bool AttributeSpellEffect(MagicSourceInstance* pSource, bool bIncreases, void* pValue, const type_info& kType,
                          MagicEffectInstance* pInstance, float fDeltaTime, int iEffectIndex) {   // 0x00519110
    if (!pValue) return false;
    bool bModBase = true;
    bool bCapHigh = false;
    float fSign = bIncreases ? 1.0f : -1.0f;
    Effect* pEffects = pSource->m_kSourceCombo.GetSourceEffects();
    float fMagnitude = (unsigned int)pInstance->m_iMagnitude;
    // Grouping the percentage product keeps the following state comparison in memory.
    float fDelta = (1.0f - (pInstance->m_fResistedPercent * 0.01f)) * fMagnitude * fSign * fDeltaTime;
    if (pInstance->m_iState == MAGIC_EFFECT_STATE_ENDING_FORTIFY) {
        if (!IsAboutZero(pInstance->m_fCumulativeMagnitude)) fDelta = -(fSign * pInstance->m_fCumulativeMagnitude);
        bCapHigh = true;
    }
    const Effect& kEffect = pEffects[iEffectIndex];
    switch (kEffect.m_sEffectID) {
    case EFFECT_ID_DRAIN_ATTRIBUTE:
    case EFFECT_ID_DRAIN_HEALTH:
    case EFFECT_ID_DRAIN_MAGICKA:
    case EFFECT_ID_DRAIN_FATIGUE:
    case EFFECT_ID_DRAIN_SKILL:
    case EFFECT_ID_RESTORE_ATTRIBUTE:
    case EFFECT_ID_RESTORE_HEALTH:
    case EFFECT_ID_RESTORE_MAGICKA:
    case EFFECT_ID_RESTORE_FATIGUE:
    case EFFECT_ID_RESTORE_SKILL:
        bCapHigh = true;
        bModBase = false;
    }
    if (g_auiEffectFlags[kEffect.m_sEffectID] & EFFECT_FLAG_NO_MAGNITUDE) fDelta = fSign;
    if (SHOWS_MAGIC_STATS()) {
        if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL) {
            Spell* pSpell = pSource->m_kSourceCombo.m_pSpell;
            char* pcText = g_kThreadSafeStringBuffer.Get();
            sprintf(pcText, "            : Spell %s", pSpell->GetObjectID());
        } else if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT) {
            Enchantment* pEnchantment = pSource->m_kSourceCombo.m_pEnchantment;
            char* pcText = g_kThreadSafeStringBuffer.Get();
            sprintf(pcText, "            : Enchanting %s", pEnchantment->GetObjectID());
        } else if (pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ALCHEMY) {
            Alchemy* pAlchemy = pSource->m_kSourceCombo.m_pAlchemy;
            char* pcText = g_kThreadSafeStringBuffer.Get();
            sprintf(pcText, "            : Alchemy %s", pAlchemy->GetObjectID());
        }
        UI_PrintConsoleLine(g_kThreadSafeStringBuffer.Get(), false);
        const char* pcCaster = pSource->m_pCaster ? pSource->m_pCaster->GetObjectID() : "Non-Actor";
        char* pcText = g_kThreadSafeStringBuffer.Get();
        sprintf(pcText, "            : Caster %s; Target %s", pcCaster, pInstance->m_pTarget->GetObjectID());
        UI_PrintConsoleLine(g_kThreadSafeStringBuffer.Get(), false);
        sprintf(g_kThreadSafeStringBuffer.Get(), "            : modifier: %f", fDelta);
        UI_PrintConsoleLine(g_kThreadSafeStringBuffer.Get(), false);
    }
    if (IsAboutZero(fDelta)) return false;
    bool bChanged = true;
    bool bAbility = pSource->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL
                    && pSource->m_kSourceCombo.m_pSpell->m_cCastType == SPELL_CAST_ABILITY && bModBase;
    bool bCapLow = !APPLIED_ONCE;
    bool bCasterIsPlayer = false;
    if (pSource->m_pCaster && ((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject()) && ((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject())->m_cActorType == ACTOR_TYPE_PLAYER) {
        bCasterIsPlayer = true;
    }
    if (kType == typeid(Statistic)) {
        Statistic* pStatistic = (Statistic*)pValue;
        bChanged = ModStatisticByEffect(pStatistic, fDelta, bAbility, bCapHigh, bCapLow);
        if (pInstance->m_pTarget->GetAttachedMobileObject()) {
            ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pStatistic);
            if (pStatistic == &((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->m_kHealth) {
                if (fDelta < 0.0f) {
                    ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->TakeDamage(fDelta, bCasterIsPlayer);
                } else if (pInstance->m_pTarget->GetAttachedMobileObject() == g_pWorldController->GetMobilePlayer()) {
                    float fBase = pStatistic->GetBase();
                    float fCurrent = pStatistic->GetCurrent();
                    UI_UpdateFillBar(g_idMenuStat_health_fillbar, fCurrent, fBase);
                }
            }
        }
    }
    // The Absorb effects: the target's value and the caster's.
    if (kType == typeid(Statistic*)) {
        Statistic** ppStatistics = (Statistic**)pValue;
        if (ppStatistics[0]) {
            bool bCap = !bAbility && (EFFECT_FLAGS & EFFECT_FLAG_APPLIED_ONCE) && pInstance->m_iState == MAGIC_EFFECT_STATE_ENDING && fDelta > 0.0f
                && ppStatistics[0]->GetCurrent() + fDelta > ppStatistics[0]->GetBase() ? true : bCapHigh;
            bChanged = ModStatisticByEffect(ppStatistics[0], fDelta, bAbility, bCap, bCapLow);
            if (pInstance->m_pTarget->GetAttachedMobileObject()) {
                ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(ppStatistics[0]);
                if (ppStatistics[0] == &((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->m_kHealth) {
                    if (fDelta < 0.0f) {
                        ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->TakeDamage(fDelta, bCasterIsPlayer);
                    } else if (pInstance->m_pTarget->GetAttachedMobileObject() == g_pWorldController->GetMobilePlayer()) {
                        float fBase = ppStatistics[0]->GetBase();
                        float fCurrent = ppStatistics[0]->GetCurrent();
                        UI_UpdateFillBar(g_idMenuStat_health_fillbar, fCurrent, fBase);
                    }
                }
            }
        }
        if (ppStatistics[1]) {
            bool bCapCaster = !APPLIED_ONCE;
            float fGain = -fDelta;
            if (ModStatisticByEffect(ppStatistics[1], fGain, bAbility, bCapCaster, bCapLow) && !bChanged) bChanged = true;
            if (pSource->m_pCaster && ((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject())) {
                ((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject())->CalcDerivedStats(ppStatistics[1]);
                if (ppStatistics[1] == &((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject())->m_kHealth) {
                    Reference* pCaster = pSource->m_pCaster;
                    if (fGain < 0.0f) {
                        // The damage is the target's change, not the caster's.
                        ((MobileActor*)pCaster->GetAttachedMobileObject())->TakeDamage(fDelta, bCasterIsPlayer);
                    } else if (pCaster->GetAttachedMobileObject() == g_pWorldController->GetMobilePlayer()) {
                        float fBase = ppStatistics[1]->GetBase();
                        float fCurrent = ppStatistics[1]->GetCurrent();
                        UI_UpdateFillBar(g_idMenuStat_health_fillbar, fCurrent, fBase);
                    }
                }
            }
        }
    }
    if (kType == typeid(Skill)) ModStatisticByEffect((Statistic*)pValue, fDelta, bAbility, bCapHigh, bCapLow);
    if (kType == typeid(int)) *(int*)pValue += (int)fDelta;
    if (kType == typeid(float)) *(float*)pValue += fDelta;
    if (bChanged && pInstance->m_iState == MAGIC_EFFECT_STATE_WORKING_FORTIFY) pInstance->m_fCumulativeMagnitude += fDelta;
    return bChanged;
}
