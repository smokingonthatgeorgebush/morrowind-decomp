// The magic effect handlers: effects that move one of the target's values, the
// cures, bound armour and a few others.
#include <game/actor.h>
#include <game/creature.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/static.h>
#include <game/statistic.h>
#include <game/ui.h>
#include <game/world_controller.h>

// The applied-once flag is tested in the argument itself: through a helper VC6
// keeps it in a stack temporary.
namespace {
inline MobileActor* Target(MagicEffectInstance* pInstance) {
    return (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
}
}

// Raises or lowers one of the actor's effect attributes.
#define CHANGE_ATTRIBUTE(bIncreases, eAttribute, eResist) \
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, bIncreases, (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1, \
                     &Target(pInstance)->m_aiEffectAttributes[eAttribute], typeid(int), eResist, 0)
#define CHANGE_HEALTH(bIncreases, eResist) \
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, bIncreases, (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1, \
                     &Target(pInstance)->m_kHealth, typeid(Statistic), eResist, 0)

#define SPELL_EFFECT(name) \
    void name(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex)

SPELL_EFFECT(SpellEffectWaterBreathing) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_WATER_BREATHING, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectSwiftSwim) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_SWIFT_SWIM, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectShield) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_SHIELD, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectJump) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_JUMP, NO_RESIST_ATTRIBUTE); }

SPELL_EFFECT(SpellEffectFireDamage) { CHANGE_HEALTH(false, EFFECT_ATTRIBUTE_RESIST_FIRE); }
SPELL_EFFECT(SpellEffectShockDamage) { CHANGE_HEALTH(false, EFFECT_ATTRIBUTE_RESIST_SHOCK); }
SPELL_EFFECT(SpellEffectFrostDamage) { CHANGE_HEALTH(false, EFFECT_ATTRIBUTE_RESIST_FROST); }
// Drain Health and Damage Health share it.
SPELL_EFFECT(SpellEffectDamageHealth) { CHANGE_HEALTH(false, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectPoison) { CHANGE_HEALTH(false, EFFECT_ATTRIBUTE_RESIST_POISON); }

SPELL_EFFECT(SpellEffectWeaknessToFire) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_FIRE, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToFrost) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_FROST, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToShock) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_SHOCK, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToMagicka) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_MAGICKA, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToCommonDisease) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_COMMON_DISEASE, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToBlightDisease) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_BLIGHT_DISEASE, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToCorprus) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_CORPRUS, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToPoison) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_POISON, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectWeaknessToNormalWeapons) { CHANGE_ATTRIBUTE(false, EFFECT_ATTRIBUTE_RESIST_NORMAL_WEAPONS, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }

SPELL_EFFECT(SpellEffectSanctuary) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_SANCTUARY, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectSilence) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_SILENCE, EFFECT_ATTRIBUTE_RESIST_MAGICKA); }
SPELL_EFFECT(SpellEffectFortifyHealth) { CHANGE_HEALTH(true, NO_RESIST_ATTRIBUTE); }

SPELL_EFFECT(SpellEffectResistFire) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_FIRE, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistFrost) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_FROST, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistShock) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_SHOCK, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistMagicka) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_MAGICKA, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistCommonDisease) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_COMMON_DISEASE, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistBlightDisease) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_BLIGHT_DISEASE, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistCorprus) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_CORPRUS, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistPoison) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_POISON, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistNormalWeapons) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_NORMAL_WEAPONS, NO_RESIST_ATTRIBUTE); }
SPELL_EFFECT(SpellEffectResistParalysis) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_RESIST_PARALYSIS, NO_RESIST_ATTRIBUTE); }

SPELL_EFFECT(SpellEffectFortifyAttack) { CHANGE_ATTRIBUTE(true, EFFECT_ATTRIBUTE_ATTACK_BONUS, NO_RESIST_ATTRIBUTE); }

// The AI effects work on creatures or on the others, and end at once on the
// wrong kind of actor.
#define CHANGE_SETTING(bIncreases, iSetting) \
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, bIncreases, (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1, \
                     &pMobile->iSetting, typeid(int), EFFECT_ATTRIBUTE_RESIST_MAGICKA, 0)

#define AI_EFFECT(name, condition, bIncreases, iSetting) \
    SPELL_EFFECT(name) { \
        MobileActor* pMobile = Target(pInstance); \
        if (condition) { \
            pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED; \
            return; \
        } \
        CHANGE_SETTING(bIncreases, iSetting); \
    }

#define CALM_EFFECT(name, condition) \
    SPELL_EFFECT(name) { \
        MobileActor* pMobile = Target(pInstance); \
        if (condition) { \
            pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED; \
            return; \
        } \
        CHANGE_SETTING(false, m_iFight); \
        if (pMobile->GetFlagInCombat()) pMobile->StopCombat(true); \
    }

CALM_EFFECT(SpellEffectCalmHumanoid, pMobile->m_cActorType == 0)
CALM_EFFECT(SpellEffectCalmCreature, pMobile->m_cActorType != 0)
AI_EFFECT(SpellEffectFrenzyHumanoid, pMobile->m_cActorType == 0, true, m_iFight)
AI_EFFECT(SpellEffectRallyHumanoid, pMobile->m_cActorType == 0, false, m_iFlee)
AI_EFFECT(SpellEffectDemoralizeHumanoid, pMobile->m_cActorType == 0, true, m_iFlee)
AI_EFFECT(SpellEffectFrenzyCreature, pMobile->m_cActorType != 0, true, m_iFight)
AI_EFFECT(SpellEffectRallyCreature, pMobile->m_cActorType != 0, false, m_iFlee)
AI_EFFECT(SpellEffectDemoralizeCreature, pMobile->m_cActorType != 0, true, m_iFlee)

#define GATHER_VALUE(iValue) \
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true, (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1, \
                     &iValue, typeid(int), NO_RESIST_ATTRIBUTE, 0)

SPELL_EFFECT(SpellEffectCureCommonDisease) {
    GATHER_VALUE(g_iCureCommonDiseaseValue);
    if (g_iCureCommonDiseaseValue > 0)
        g_pWorldController->m_pMagicInstanceController->ClearSpellEffect(pInstance->m_pTarget, 3, 100, true);
}

SPELL_EFFECT(SpellEffectCureBlightDisease) {
    GATHER_VALUE(g_iCureBlightDiseaseValue);
    if (g_iCureBlightDiseaseValue > 0)
        g_pWorldController->m_pMagicInstanceController->ClearSpellEffect(pInstance->m_pTarget, 2, 100, true);
}

SPELL_EFFECT(SpellEffectDispel) {
    GATHER_VALUE(g_iDispelValue);
    if (g_iDispelValue > 0)
        g_pWorldController->m_pMagicInstanceController->ClearSpellEffect(pInstance->m_pTarget, 0, g_iDispelValue, false);
}

SPELL_EFFECT(SpellEffectRemoveCurse) {
    GATHER_VALUE(g_iRemoveCurseValue);
    if (g_iRemoveCurseValue > 0)
        g_pWorldController->m_pMagicInstanceController->ClearSpellEffect(pInstance->m_pTarget, 4, g_iRemoveCurseValue, true);
}

SPELL_EFFECT(SpellEffectCureCorprus) {
    GATHER_VALUE(g_iCureCorprusValue);
    if (g_iCureCorprusValue > 0)
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(pInstance->m_pTarget, 132, 100);
}

SPELL_EFFECT(SpellEffectCureParalyzation) {
    GATHER_VALUE(g_iCureParalyzationValue);
    if (g_iCureParalyzationValue > 0)
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(pInstance->m_pTarget, 45, 100);
}

SPELL_EFFECT(SpellEffectCurePoison) {
    GATHER_VALUE(g_iCurePoisonValue);
    if (g_iCurePoisonValue > 0)
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(pInstance->m_pTarget, 27, 100);
}

#define SETTING_STRING(eSetting) ((const char*)g_pWorldController->GetGameSettingValue(eSetting))
#define BOUND_ARMOR(name, eSetting) \
    SPELL_EFFECT(name) { \
        TriggerSpellBoundArmorEvent(pSource, fDeltaTime, pInstance, iEffectIndex, SETTING_STRING(eSetting), 0); \
    }

BOUND_ARMOR(SpellEffectBoundCuirass, GMST_sMagicBoundCuirassID)
BOUND_ARMOR(SpellEffectBoundHelm, GMST_sMagicBoundHelmID)
BOUND_ARMOR(SpellEffectBoundBoots, GMST_sMagicBoundBootsID)
BOUND_ARMOR(SpellEffectBoundShield, GMST_sMagicBoundShieldID)

SPELL_EFFECT(SpellEffectBoundGloves) {
    TriggerSpellBoundArmorEvent(pSource, fDeltaTime, pInstance, iEffectIndex,
                                SETTING_STRING(GMST_sMagicBoundLeftGauntletID), SETTING_STRING(GMST_sMagicBoundRightGauntletID));
}

// The elemental shields also give their resistance, by the magnitude gathered.
#define ELEMENTAL_SHIELD(name, eAttribute) \
    SPELL_EFFECT(name) { \
        int iValue = 0; \
        GATHER_VALUE(iValue); \
        Target(pInstance)->m_aiEffectAttributes[eAttribute] += iValue; \
    }

ELEMENTAL_SHIELD(SpellEffectFireShield, EFFECT_ATTRIBUTE_RESIST_FIRE)
ELEMENTAL_SHIELD(SpellEffectFrostShield, EFFECT_ATTRIBUTE_RESIST_FROST)
ELEMENTAL_SHIELD(SpellEffectLightningShield, EFFECT_ATTRIBUTE_RESIST_SHOCK)

SPELL_EFFECT(SpellEffectRestoreHealth) {
    Statistic* pHealth = &Target(pInstance)->m_kHealth;
    if (SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true, (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1,
                         pHealth, typeid(Statistic), NO_RESIST_ATTRIBUTE, 0)
        && pInstance->m_pTarget->GetAttachedMobileObject())
        ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pHealth);
}

#define APPLIED_ONCE ((g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1)
#define CHANGE_VALUE(bIncreases, pValue, kType, eResist) \
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, bIncreases, APPLIED_ONCE, pValue, kType, eResist, 0)
// Inline helpers keep the original's evaluation order: the player is asked for
// first, and both values are read into temporaries.
namespace {
inline bool Same(MobileObject* pMobile, MobileObject* pOther) {
    return pMobile == pOther;
}

inline void UpdateBar(const UI_ID& id, Statistic* const& pStat) {
    float fBase = pStat->GetBase();
    float fCurrent = pStat->GetCurrent();
    UI_UpdateFillBar(id, fCurrent, fBase);
}
}
#define IS_PLAYER(pReference) Same((pReference)->GetAttachedMobileObject(), g_pWorldController->GetMobilePlayer())
#define UPDATE_BAR(id, pStat) UpdateBar(id, pStat)

// Drain and Damage Magicka, and the same for fatigue.
#define DAMAGE_BAR_EFFECT(name, bIncreases, kStat, id, eResist) \
    SPELL_EFFECT(name) { \
        Statistic* pStat = &Target(pInstance)->kStat; \
        bool bChanged = CHANGE_VALUE(bIncreases, pStat, typeid(Statistic), eResist); \
        if (IS_PLAYER(pInstance->m_pTarget) && bChanged) UPDATE_BAR(id, pStat); \
    }

DAMAGE_BAR_EFFECT(SpellEffectDamageMagicka, false, m_kMagicka, g_idMenuStat_magic_fillbar, EFFECT_ATTRIBUTE_RESIST_MAGICKA)
DAMAGE_BAR_EFFECT(SpellEffectDamageFatigue, false, m_kFatigue, g_idMenuStat_fatigue_fillbar, EFFECT_ATTRIBUTE_RESIST_MAGICKA)
DAMAGE_BAR_EFFECT(SpellEffectFortifyMagicka, true, m_kMagicka, g_idMenuStat_magic_fillbar, NO_RESIST_ATTRIBUTE)
DAMAGE_BAR_EFFECT(SpellEffectFortifyFatigue, true, m_kFatigue, g_idMenuStat_fatigue_fillbar, NO_RESIST_ATTRIBUTE)

#define RESTORE_BAR_EFFECT(name, kStat, id) \
    SPELL_EFFECT(name) { \
        Statistic* pStat = &Target(pInstance)->kStat; \
        if (CHANGE_VALUE(true, pStat, typeid(Statistic), NO_RESIST_ATTRIBUTE)) { \
            if (pInstance->m_pTarget->GetAttachedMobileObject()) \
                ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pStat); \
            if (IS_PLAYER(pInstance->m_pTarget)) UPDATE_BAR(id, pStat); \
        } \
    }

RESTORE_BAR_EFFECT(SpellEffectRestoreMagicka, m_kMagicka, g_idMenuStat_magic_fillbar)
RESTORE_BAR_EFFECT(SpellEffectRestoreFatigue, m_kFatigue, g_idMenuStat_fatigue_fillbar)

// The effects on an attribute or a skill end at once when none is chosen.
#define CHOSEN_OR_RETIRE(iChosen, m_cID) \
    int iChosen = pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_cID; \
    if (iChosen == -1) { \
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED; \
        return; \
    }

// NOT MATCHING YET (0x00460040): VC6 gives the statistic, the attribute and the
// instance different registers from the original's, one byte shorter. Tried the
// lookup through a pointer, a reference and a signed char, and the update
// through a helper.
// NOT MATCHING YET (0x00462330): the same, and the original also keeps the
// player on the stack across the comparison.
#define ATTRIBUTE_EFFECT(name, bIncreases, eResist) \
    SPELL_EFFECT(name) { \
        CHOSEN_OR_RETIRE(iAttribute, m_cAttributeID) \
        Statistic* pStat = &Target(pInstance)->m_akAttributes[iAttribute]; \
        bool bChanged = CHANGE_VALUE(bIncreases, pStat, typeid(Statistic), eResist); \
        if (IS_PLAYER(pInstance->m_pTarget) && bChanged) UI_UpdatePlayerAttribute(pStat->GetCurrent(), iAttribute); \
    }

ATTRIBUTE_EFFECT(SpellEffectDamageAttribute, false, EFFECT_ATTRIBUTE_RESIST_MAGICKA)
ATTRIBUTE_EFFECT(SpellEffectFortifyAttribute, true, NO_RESIST_ATTRIBUTE)

// NOT MATCHING YET (0x00461f40): the same register choice, three bytes shorter.
SPELL_EFFECT(SpellEffectRestoreAttribute) {
    CHOSEN_OR_RETIRE(iAttribute, m_cAttributeID)
    Statistic* pStat = &Target(pInstance)->m_akAttributes[iAttribute];
    if (CHANGE_VALUE(true, pStat, typeid(Statistic), NO_RESIST_ATTRIBUTE)) {
        if (pInstance->m_pTarget->GetAttachedMobileObject())
            ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pStat);
        if (IS_PLAYER(pInstance->m_pTarget)) UI_UpdatePlayerAttribute(pStat->GetCurrent(), iAttribute);
    }
}

#define SKILL_EFFECT(name, bIncreases, eResist) \
    SPELL_EFFECT(name) { \
        CHOSEN_OR_RETIRE(iSkill, m_cSkillID) \
        SkillStatistic* pSkill = Target(pInstance)->GetSkillStatistic(iSkill); \
        bool bChanged = CHANGE_VALUE(bIncreases, pSkill, typeid(Statistic), eResist); \
        if (IS_PLAYER(pInstance->m_pTarget) && bChanged) UI_FlagSkillUpdated(1); \
    }

SKILL_EFFECT(SpellEffectDamageSkill, false, EFFECT_ATTRIBUTE_RESIST_MAGICKA)
SKILL_EFFECT(SpellEffectFortifySkill, true, NO_RESIST_ATTRIBUTE)

// The absorb effects hand SpellEffectEvent the target's value and the
// caster's, when the caster is still an actor.
#define ABSORB_PAIR(member) \
    Statistic* apStats[2]; \
    apStats[0] = &Target(pInstance)->member; \
    if (pSource->m_pCaster && pSource->m_pCaster->GetAttachedMobileObject() \
        && pSource->m_pCaster->GetAttachedMobileObject()->IsActor()) \
        apStats[1] = &((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject())->member; \
    else \
        apStats[1] = 0;

SPELL_EFFECT(SpellEffectAbsorbHealth) {
    ABSORB_PAIR(m_kHealth)
    CHANGE_VALUE(false, apStats, typeid(Statistic*), EFFECT_ATTRIBUTE_RESIST_MAGICKA);
}

#define ABSORB_BAR_EFFECT(name, member, id) \
    SPELL_EFFECT(name) { \
        ABSORB_PAIR(member) \
        bool bChanged = CHANGE_VALUE(false, apStats, typeid(Statistic*), EFFECT_ATTRIBUTE_RESIST_MAGICKA); \
        if (IS_PLAYER(pInstance->m_pTarget) && bChanged) UPDATE_BAR(id, apStats[0]); \
        if (IS_PLAYER(pSource->m_pCaster) && bChanged) UPDATE_BAR(id, apStats[1]); \
    }

ABSORB_BAR_EFFECT(SpellEffectAbsorbMagicka, m_kMagicka, g_idMenuStat_magic_fillbar)
ABSORB_BAR_EFFECT(SpellEffectAbsorbFatigue, m_kFatigue, g_idMenuStat_fatigue_fillbar)

#define DETECT_EFFECT(name, iObjectType) \
    SPELL_EFFECT(name) { \
        int iMagnitude = 0; \
        GATHER_VALUE(iMagnitude); \
        TriggerDetectEvent(pSource, pInstance, iMagnitude, iObjectType, iEffectIndex); \
    }

DETECT_EFFECT(SpellEffectDetectEnchantment, 'HCNE')
DETECT_EFFECT(SpellEffectDetectKey, 'KCOL')

// A werewolf detects people instead of animals.
SPELL_EFFECT(SpellEffectDetectAnimal) {
    int iMagnitude = 0;
    GATHER_VALUE(iMagnitude);
    if (g_pWorldController->GetMobilePlayer()->GetFlagWerewolf())
        TriggerDetectEvent(pSource, pInstance, iMagnitude, '_CPN', iEffectIndex);
    else
        TriggerDetectEvent(pSource, pInstance, iMagnitude, 'AERC', iEffectIndex);
}

SPELL_EFFECT(SpellEffectCommandCreature) { TriggerCommandEvent(pSource, fDeltaTime, pInstance, iEffectIndex, false); }
SPELL_EFFECT(SpellEffectCommandHumanoid) { TriggerCommandEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true); }

SPELL_EFFECT(SpellEffectTelekinesis) {
    int iMagnitude = 0;
    MobileActor* pMobile = Target(pInstance);
    GATHER_VALUE(iMagnitude);
    if (iMagnitude) {
        // 22 units to the foot.
        int iDistance = ((MobilePlayer*)pMobile)->GetTelekinesis() + 22 * iMagnitude;
        if (pMobile == g_pWorldController->GetMobilePlayer())
            ((MobilePlayer*)pInstance->m_pTarget->GetAttachedMobileObject())->SetTelekinesis(iDistance);
    }
}

// Only creatures of the undead type can be turned.
SPELL_EFFECT(SpellEffectTurnUndead) {
    MobileCreature* pMobile = (MobileCreature*)Target(pInstance);
    if (pMobile->m_cActorType != 0) {
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        return;
    }
    if (pMobile->m_pCreatureInstance && pMobile->m_pCreatureInstance->GetBaseActor()
        && ((Creature*)pMobile->m_pCreatureInstance->GetBaseActor())->m_kData.m_iType != 2) {
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        return;
    }
    CHANGE_SETTING(true, m_iFlee);
}

SPELL_EFFECT(SpellEffectStuntedMagicka) {
    int iMagnitude = 0;
    GATHER_VALUE(iMagnitude);
    MobileActor* pMobile = Target(pInstance);
    if (pMobile && iMagnitude) {
        if (iMagnitude > 0)
            pMobile->m_uiActorFlags |= 0x40000;
        else
            pMobile->m_uiActorFlags &= ~0x40000;
    }
}

#define SHOW_TELEPORT_DISABLED() \
    UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sTeleportDisabled), 0, true)

// Mark and Recall act once, when the magnitude comes through (negative, as the
// effect "decreases").
SPELL_EFFECT(SpellEffectMark) {
    int iMagnitude = 0;
    MobileActor* pMobile = Target(pInstance);
    CHANGE_VALUE(false, &iMagnitude, typeid(int), NO_RESIST_ATTRIBUTE);
    if (iMagnitude < 0) {
        if (pMobile == g_pWorldController->GetMobilePlayer()) {
            if (!g_pWorldController->m_bFlagTeleportingDisabled)
                ((MobilePlayer*)pMobile)->SetMarkLocation();
            else
                SHOW_TELEPORT_DISABLED();
        }
        pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
    }
}

SPELL_EFFECT(SpellEffectRecall) {
    if (g_bRecallRunning) return;
    g_bRecallRunning = true;
    int iMagnitude = 0;
    MobileActor* pMobile = Target(pInstance);
    CHANGE_VALUE(false, &iMagnitude, typeid(int), NO_RESIST_ATTRIBUTE);
    if (iMagnitude < 0) {
        if (pMobile == g_pWorldController->GetMobilePlayer()) {
            if (!g_pWorldController->m_bFlagTeleportingDisabled)
                ((MobilePlayer*)pMobile)->RecallToMarkLocation();
            else
                SHOW_TELEPORT_DISABLED();
        }
        pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
    }
    g_bRecallRunning = false;
}

// Written as "not negligible", in place: the other forms tried give different
// branches.
#define IS_SIGNIFICANT(fValue) (!((fValue) > 0.0f ? (fValue) < 0.001f : -(fValue) < 0.001f))

#define IS_ABILITY (pSource->m_kSourceCombo.m_pSpell->m_cCastType == 1)

// Burden adds to the encumbrance and Feather takes from it.
#define ENCUMBRANCE_EFFECT(name, bIncreases, eResist) \
    SPELL_EFFECT(name) { \
        float fMagnitude = 0.0f; \
        CHANGE_VALUE(bIncreases, &fMagnitude, typeid(float), eResist); \
        if (IS_SIGNIFICANT(fMagnitude)) { \
            Statistic* pEncumbrance = &Target(pInstance)->m_kEncumbrance; \
            if (pEncumbrance) { \
                bool bAbility = IS_ABILITY; \
                ModStatisticByEffect(pEncumbrance, fMagnitude, bAbility, false, !APPLIED_ONCE); \
                if (pInstance->m_pTarget->GetAttachedMobileObject()) \
                    ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pEncumbrance); \
            } \
            if (IS_PLAYER(pInstance->m_pTarget)) UI_UpdateEncumbrance(); \
        } \
    }

ENCUMBRANCE_EFFECT(SpellEffectBurden, true, EFFECT_ATTRIBUTE_RESIST_MAGICKA)
ENCUMBRANCE_EFFECT(SpellEffectFeather, false, NO_RESIST_ATTRIBUTE)

// A tenth of the magnitude goes to the magicka multiplier.
SPELL_EFFECT(SpellEffectFortifyMagickaMultiplier) {
    float fMagnitude = 0.0f;
    CHANGE_VALUE(true, &fMagnitude, typeid(float), NO_RESIST_ATTRIBUTE);
    if (IS_SIGNIFICANT(fMagnitude)) {
        Statistic* pMultiplier = &Target(pInstance)->m_kMagickaMultiplier;
        ModStatisticByEffect(pMultiplier, fMagnitude * 0.1f, IS_ABILITY, false, false);
        ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pMultiplier);
    }
}

SPELL_EFFECT(SpellEffectWaterWalking) {
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true, APPLIED_ONCE,
                     &Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_WATER_WALKING], typeid(int),
                     NO_RESIST_ATTRIBUTE, &CheckWaterWalking);
    if (pInstance->m_iState >= MAGIC_EFFECT_STATE_ENDING)
        pInstance->m_pTarget->GetAttachedMobileObject()->SetActorFlag8(true);
}

// Only the player can see in the dark; the magnitude is a percentage.
SPELL_EFFECT(SpellEffectNightEye) {
    int iMagnitude = 0;
    MobileActor* pMobile = Target(pInstance);
    GATHER_VALUE(iMagnitude);
    if (iMagnitude > 0 && pMobile != g_pWorldController->GetMobilePlayer()) {
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        return;
    }
    if (iMagnitude) {
        float fNightEye = iMagnitude * 0.01f;
        if (fNightEye > 1.0f)
            fNightEye = 1.0f;
        else if (fNightEye < -1.0f)
            fNightEye = -1.0f;
        fNightEye += ((MobilePlayer*)pMobile)->GetNightEye();
        if (pMobile == g_pWorldController->GetMobilePlayer()) ((MobilePlayer*)pMobile)->SetNightEye(fNightEye);
    }
}

SPELL_EFFECT(SpellEffectRestoreSkill) {
    CHOSEN_OR_RETIRE(iSkill, m_cSkillID)
    SkillStatistic* pSkill = Target(pInstance)->GetSkillStatistic(iSkill);
    if (CHANGE_VALUE(true, pSkill, typeid(Statistic), NO_RESIST_ATTRIBUTE)) {
        if (pInstance->m_pTarget->GetAttachedMobileObject())
            ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->CalcDerivedStats(pSkill);
        if (IS_PLAYER(pInstance->m_pTarget)) UI_FlagSkillUpdated(1);
    }
}

// NOT MATCHING YET (0x004627f0): the instance and the player swap esi and edi in
// the first player test (5 bytes). Tried locals, a reference to the caster and
// both operand orders.
SPELL_EFFECT(SpellEffectAbsorbAttribute) {
    int iAttribute = pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_cAttributeID;
    ABSORB_PAIR(m_akAttributes[iAttribute])
    bool bChanged = CHANGE_VALUE(false, apStats, typeid(Statistic*), EFFECT_ATTRIBUTE_RESIST_MAGICKA);
    if (IS_PLAYER(pInstance->m_pTarget) && bChanged) UI_UpdatePlayerAttribute(apStats[0]->GetCurrent(), iAttribute);
    MobileObject* pCasterMobile = pSource->m_pCaster->GetAttachedMobileObject();
    if (pCasterMobile == g_pWorldController->GetMobilePlayer() && bChanged) UI_UpdatePlayerAttribute(apStats[1]->GetCurrent(), iAttribute);
}

// NOT MATCHING YET (0x00462cc0): the same register choice as Absorb Attribute,
// one byte longer.
SPELL_EFFECT(SpellEffectAbsorbSkill) {
    int iSkill = pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_cSkillID;
    Statistic* apStats[2];
    apStats[0] = Target(pInstance)->GetSkillStatistic(iSkill);
    if (pSource->m_pCaster && pSource->m_pCaster->GetAttachedMobileObject()
        && pSource->m_pCaster->GetAttachedMobileObject()->IsActor())
        apStats[1] = ((MobileActor*)pSource->m_pCaster->GetAttachedMobileObject())->GetSkillStatistic(iSkill);
    else
        apStats[1] = 0;
    bool bChanged = CHANGE_VALUE(false, apStats, typeid(Statistic*), EFFECT_ATTRIBUTE_RESIST_MAGICKA);
    if (IS_PLAYER(pInstance->m_pTarget) && bChanged) UI_FlagSkillUpdated(1);
    MobileObject* pCasterMobile = pSource->m_pCaster->GetAttachedMobileObject();
    if (pCasterMobile == g_pWorldController->GetMobilePlayer() && bChanged) UI_FlagSkillUpdated(1);
}

#define INTERVENTION_EFFECT(name, bRunning, pMarker) \
    SPELL_EFFECT(name) { \
        if (bRunning) return; \
        bRunning = true; \
        int iMagnitude = 0; \
        CHANGE_VALUE(false, &iMagnitude, typeid(int), NO_RESIST_ATTRIBUTE); \
        if (iMagnitude < 0) { \
            if (IS_PLAYER(pInstance->m_pTarget)) { \
                if (!g_pWorldController->m_bFlagTeleportingDisabled) \
                    TeleportToNearestMarker(pSource, pMarker, iEffectIndex); \
                else \
                    SHOW_TELEPORT_DISABLED(); \
            } \
            pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING; \
        } \
        bRunning = false; \
    }

INTERVENTION_EFFECT(SpellEffectDivineIntervention, g_bDivineInterventionRunning, g_pDivineMarker)
INTERVENTION_EFFECT(SpellEffectAlmsiviIntervention, g_bAlmsiviInterventionRunning, g_pTempleMarker)
