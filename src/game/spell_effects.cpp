// Magic effects that move one of the target's values, cure effects and bound
// armour.
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/statistic.h>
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
