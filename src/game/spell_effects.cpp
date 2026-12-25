// The magic effect handlers: effects that move one of the target's values, the
// cures, bound armour and a few others.
#include <game/actor.h>
#include <game/iterated_list.h>
#include <game/armor.h>
#include <game/game.h>
#include <game/audio_controller.h>
#include <game/creature.h>
#include <game/fader.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/static.h>
#include <game/statistic.h>
#include <game/ui.h>
#include <game/vfx_manager.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>
#include <game/object_type.h>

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

// Spell Absorption and Reflect (effects 67 and 68). Nothing changes here: the
// spells that land read the magnitude.
SPELL_EFFECT(SpellEffectSpellAbsorption) { CHANGE_VALUE(true, 0, typeid(void*), NO_RESIST_ATTRIBUTE); }

// Levitate (effect 10). Where levitation is disabled it ends at once, with a
// message.
SPELL_EFFECT(SpellEffectLevitate) {
    if (!g_pWorldController->m_bFlagLevitationDisabled) {
        MobileActor* pMobile = Target(pInstance);
        int* piLevitate = &pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_LEVITATE];
        CHANGE_VALUE(true, piLevitate, typeid(int), NO_RESIST_ATTRIBUTE);
        pMobile->SetLevitating(*piLevitate > 0);
        if (!pMobile->GetMovementBit(13) && !pMobile->GetMovementSwimming()) pMobile->JumpingFalling(true);
    } else {
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sLevitateDisabled), 0, true);
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        if (pInstance->m_pVisual) {
            g_pWorldController->m_pVFXManager->Remove(pInstance->m_pVisual);
            pInstance->m_pVisual = 0;
        }
    }
}

// Paralyze (effect 45): the actor stops where it is, and drops if it flies.
// NOT MATCHING YET (0x00461350): the original stores the AI state before it
// loads the vtable for the call after it, and uses eax for the vtable and the
// last flag test (one byte shorter). Tried: SetAIBehaviorState, a separate
// MobileActor or ActionData pointer for the stores, and the flag tests written
// out or through parameterless accessors, and the target looked up without
// Target().
SPELL_EFFECT(SpellEffectParalyze) {
    MobileActor* pMobile = Target(pInstance);
    int* piParalyze = &pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE];
    CHANGE_VALUE(true, piParalyze, typeid(int), EFFECT_ATTRIBUTE_RESIST_PARALYSIS);
    if (*piParalyze > 0) {
        if (!pMobile->GetActorBit(9)) pMobile->SetInstantVelocity(NiPoint3::ZERO);
        if (pMobile->GetMovementBit(13)) {
            if (pMobile->IsActor()) {
                if (!pMobile->IsUnderwater(64.0f)) {
                    pMobile->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_CORPSE_FALLING;
                    pMobile->JumpingFalling(true);
                } else {
                    pMobile->SetConstantVelocity(NiPoint3::ZERO);
                    pMobile->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
                    pMobile->ClearUseAirPhysicsFlag();
                }
            } else {
                pMobile->ClearMovementFlags();
                pMobile->JumpingFalling(true);
            }
        } else if (pMobile->GetMovementSwimming()) {
            if (pMobile->IsActor()) pMobile->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_CORPSE_FLOATING_UP;
            else pMobile->ClearMovementFlags();
        }
        if (!pMobile->GetMovementBit(14)) {
            pMobile->ClearMovementFlags();
            pMobile->SetConstantVelocity(NiPoint3::ZERO);
        }
    }
}

// Invisibility (effect 39): the actor fades, to a quarter for the player. An
// attack or a cast (attack states 3, 4, 10 and 16) breaks it.
// The attack state is read through a reference to the action data, looked up
// without Target(): VC6 then adds the two offsets apart.
SPELL_EFFECT(SpellEffectInvisibility) {
    int iBefore = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY];
    CHANGE_VALUE(true, &Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY], typeid(int), NO_RESIST_ATTRIBUTE);
    ActorAnimationController* pController = Target(pInstance)->GetAnimationController();
    if (Target(pInstance)->GetAnimationController()) {
        int iInvisibility = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY];
        if (iInvisibility > 0) {
            if (iInvisibility != iBefore || pController->GetOpacity() == 1.0f) {
                MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
                if (pPlayer == Target(pInstance)) pController->SetOpacity(0.25f);
                else pController->SetOpacity(0.05f);
            }
        } else {
            pController->SetOpacity(1.0f);
        }
    }
    if (pInstance->m_iState != MAGIC_EFFECT_STATE_RETIRED) {
        ActionData& kAction = ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->m_kActionData;
        switch (kAction.m_ucAnimStateAttack) {
        case 3:
        case 4:
        case 10:
        case 16:
            pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
            break;
        }
    }
}

// Chameleon (effect 40): the actor fades by its chameleon value, to at most
// 75% and, for the player, at least 25%. Invisibility, if any, wins. The
// opacity calls look the target up without Target(), so that the opacity is
// worked out before it.
SPELL_EFFECT(SpellEffectChameleon) {
    int iBefore = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON];
    CHANGE_VALUE(true, &Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON], typeid(int), NO_RESIST_ATTRIBUTE);
    if (Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY] > 0) return;
    if (!Target(pInstance)->GetAnimationController()) return;
    int iNow = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON];
    if (iNow > 0) {
        if (iBefore == iNow && Target(pInstance)->GetAnimationController()->GetOpacity() < 1.0f) return;
        int iChameleon = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON];
        if (iChameleon >= 75) iChameleon = 75;
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        if (pPlayer == Target(pInstance) && iChameleon <= 25) iChameleon = 25;
        ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->GetAnimationController()->SetOpacity(1.0f - iChameleon * 0.01f);
    } else {
        ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->GetAnimationController()->SetOpacity(1.0f);
    }
}

// Blind (effect 47). The player's view darkens through the blindness fader;
// other actors keep the value, which their attacks read.
SPELL_EFFECT(SpellEffectBlind) {
    if (IS_PLAYER(pInstance->m_pTarget)) {
        int iBlind = 0;
        CHANGE_VALUE(true, &iBlind, typeid(int), EFFECT_ATTRIBUTE_RESIST_MAGICKA);
        if (iBlind) {
            float fAlpha = iBlind * 0.01f;
            if (fAlpha > 1.0f) fAlpha = 1.0f;
            else if (fAlpha < -1.0f) fAlpha = -1.0f;
            g_pWorldController->m_pBlindnessFader->ModAlpha(fAlpha, 0.0f);
            if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
                g_pWorldController->GetMobilePlayer()->ModEffectAttribute(EFFECT_ATTRIBUTE_BLIND, -iBlind, false);
            }
        }
    } else if (Target(pInstance)) {
        MobileActor* pMobile = Target(pInstance);
        int iBlind = pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_BLIND];
        CHANGE_VALUE(true, &iBlind, typeid(int), EFFECT_ATTRIBUTE_RESIST_MAGICKA);
        if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
            pMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_BLIND] = iBlind;
        }
    }
}

// Sound (effect 48): the player hears a noise, louder the stronger the effect.
SPELL_EFFECT(SpellEffectSound) {
    if (!Target(pInstance)) {
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        return;
    }
    int iBefore = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_SOUND];
    if (!CHANGE_VALUE(false, &Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_SOUND], typeid(int), EFFECT_ATTRIBUTE_RESIST_MAGICKA)) return;
    if (!IS_PLAYER(pInstance->m_pTarget)) return;
    int iNow = Target(pInstance)->m_aiEffectAttributes[EFFECT_ATTRIBUTE_SOUND];
    if (iNow < iBefore) {
        Reference* pPlayerReference = g_pWorldController->GetMobilePlayer()->m_pReference;
        Sound* pSound = g_pDataHandler->AddSoundById("magic sound", pPlayerReference, 1, (unsigned char)(iBefore - iNow), 1.0f, 0);
        if (pSound) {
            pInstance->m_apCreatedData[0] = new EquipmentStack;
            pInstance->m_apCreatedData[0]->m_pObject = (BaseObject*)pSound;
        }
    } else if (pInstance->m_apCreatedData[0]) {
        if (pInstance->m_apCreatedData[0]->m_pObject) {
            g_pDataHandler->RemoveSound((Sound*)pInstance->m_apCreatedData[0]->m_pObject, g_pWorldController->GetMobilePlayer()->m_pReference);
        }
        delete pInstance->m_apCreatedData[0];
        pInstance->m_apCreatedData[0] = 0;
    }
}

// The record type of an object. Taking the object as an argument makes VC6
// load it into eax and point ecx at the tag with lea, as the original does.
inline int ObjectType(BaseObject* pObject) {
    return pObject->m_kObjectType.Get();
}

// Plays an effect's sound at the target, at the effects volume, after warning
// when the target is not a reference.
#define EFFECT_SOUND(pReference, pcSound) \
    if ((pReference) && ObjectType(pReference) != OBJECT_TYPE_REFERENCE) {   \
        ReportWarning("SpellEffect adding sound '" pcSound "' for invalid target!"); \
    } \
    g_pDataHandler->AddSoundById(pcSound, (pReference), 0, \
        g_pWorldController->m_pAudioController->m_ucVolumeEffects * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250, 1.0f, 0);

// Disintegrate Armor (effect 38) picks the piece to wear down: the first
// equipped armour piece, replaced by a later one only where the slot order
// below allows, and the shield at once.
inline void ChooseArmorToDisintegrate(MagicEffectInstance* pInstance, Actor* pActor) {
    int iChosenSlot = -1;
    for (IteratedList::Node* pNode = pActor->m_kEquipment.GetFirst(); pNode; pNode = pActor->m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() != OBJECT_TYPE_ARMOR) continue;
        switch (((Armor*)pStack->m_pObject)->m_iSlot) {
        case 1:
            if (iChosenSlot == 8) continue;
            break;
        case 2:
            switch (iChosenSlot) { case 1: case 8: continue; }
            break;
        case 3:
            switch (iChosenSlot) { case 1: case 2: case 8: continue; }
            break;
        case 9:
            switch (iChosenSlot) { case 1: case 2: case 3: case 8: continue; }
            break;
        case 10:
            switch (iChosenSlot) { case 1: case 2: case 3: case 8: case 9: continue; }
            break;
        case 6:
            switch (iChosenSlot) { case 1: case 2: case 3: case 8: case 9: case 10: continue; }
            break;
        case 7:
            switch (iChosenSlot) { case 1: case 2: case 3: case 6: case 8: case 9: case 10: continue; }
            break;
        case 0:
            switch (iChosenSlot) { case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: continue; }
            break;
        case 4:
            switch (iChosenSlot) { case 0: case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: continue; }
            break;
        case 5:
            switch (iChosenSlot) { case 0: case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 9: case 10: continue; }
            break;
        case 8:
            break;
        default:
            continue;
        }
        pInstance->m_apCreatedData[0] = pStack;
        iChosenSlot = ((Armor*)pStack->m_pObject)->m_iSlot;
        if (iChosenSlot == 8) break;
    }
}

// NOT MATCHING YET (0x004608c0): 6 bytes. Same size; in the inner switches for
// slots 3 and 9 the original tests "== 8" with je to the skip and jmp to the
// choose block, ours with jne/jmp the other way. Tried: default: break, the 8
// case first, split case groups, if chains (three forms) and an inverted
// switch. The outer case order (1,2,3,9,10,6,7,0,4,5,8) is already right.
// Disintegrate Armor (effect 38): wears down a piece of an NPC's armour and
// unequips it once it breaks. Any other target retires the effect.
SPELL_EFFECT(SpellEffectDisintegrateArmor) {
    if (pInstance->m_pTarget->m_pBaseObject->IsActorInstance()
        && (ObjectType(pInstance->m_pTarget->m_pBaseObject) == OBJECT_TYPE_NPC_CLONE
            || ObjectType(pInstance->m_pTarget->m_pBaseObject) == OBJECT_TYPE_NPC)) {
        Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
        if (pInstance->m_apCreatedData[0] || pInstance->m_iState >= MAGIC_EFFECT_STATE_ENDING
            || (ChooseArmorToDisintegrate(pInstance, pActor), pInstance->m_apCreatedData[0] != 0)) {
            if (pInstance->m_apCreatedData[0]) {
                CHANGE_VALUE(false, &pInstance->m_apCreatedData[0]->m_pItemData->m_iCondition, typeid(int), EFFECT_ATTRIBUTE_SANCTUARY);
            } else {
                CHANGE_VALUE(false, 0, typeid(void), EFFECT_ATTRIBUTE_SANCTUARY);
            }
            if (pInstance->m_apCreatedData[0] && pInstance->m_apCreatedData[0]->m_pItemData->m_iCondition < 1) {
                pInstance->m_apCreatedData[0]->m_pItemData->m_iCondition = 0;
                pActor->UnequipItem(pInstance->m_apCreatedData[0]->m_pObject, true, (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject(), true,
                                    pInstance->m_apCreatedData[0]->m_pItemData);
                pInstance->m_apCreatedData[0] = 0;
                if (pInstance->m_iState != MAGIC_EFFECT_STATE_RETIRED) pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
            }
            return;
        }
    }
    pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
}

// Lock (effect 12): locks a door or a container that is not organic, unless it
// is already locked at least as tightly.
SPELL_EFFECT(SpellEffectLock) {
    int iLevel = 0;
    CHANGE_VALUE(true, &iLevel, typeid(int), NO_RESIST_ATTRIBUTE);
    if (iLevel <= 0) return;
    if (ObjectType(pInstance->m_pTarget->m_pBaseObject) != OBJECT_TYPE_DOOR
        && ObjectType(pInstance->m_pTarget->m_pBaseObject) != OBJECT_TYPE_CONTAINER) {
        return;
    }
    if (ObjectType(pInstance->m_pTarget->m_pBaseObject) == OBJECT_TYPE_CONTAINER
        && ((Actor*)pInstance->m_pTarget->m_pBaseObject)->IsOrganic()) {
        return;
    }
    LockData* pLock = (LockData*)pInstance->m_pTarget->GetAttachedLockData();
    if (!pLock) {
        pLock = pInstance->m_pTarget->GetOrAddLockData();
        pLock->m_pKey = 0;
        pLock->m_pTrap = 0;
    }
    if ((pLock->m_iLocked & 1) && pLock->m_iLevel >= iLevel) return;
    pLock->m_iLocked |= 1;
    pLock->m_iLevel = iLevel;
    pInstance->m_pTarget->SetObjectModified(true);
    EFFECT_SOUND(pInstance->m_pTarget, "Open Lock")
    UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicLockSuccess), 0, true);
    g_pGame->ClearTarget();
}

// Soultrap (effect 58). On the cast the caster needs a soul gem and the victim
// must be a creature with a soul; the magnitude field marks the trap as set.
// When the victim dies under it the soul goes into a gem.
SPELL_EFFECT(SpellEffectSoultrap) {
    int iChange = 0;
    CHANGE_VALUE(false, &iChange, typeid(int), NO_RESIST_ATTRIBUTE);
    if (!pSource->m_pCaster) return;
    MobileActor* pVictim = Target(pInstance);
    MobileActor* pCaster = (MobileActor*)pSource->m_pCaster->GetAttachedMobileObject();
    if (iChange < 0) {
        pInstance->m_fCumulativeMagnitude = 1.0f;
        if (!pCaster->GetActorBase()->m_kInventory.CountSoulGems()) {
            pInstance->m_fCumulativeMagnitude = 0.0f;
            pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
            return;
        }
        if (pVictim->m_cActorType == 0) {
            CreatureData* pData = &((CreatureInstance*)pVictim->GetActorBase())->m_pCreature->m_kData;
            if (pData->m_iSoul) return;
        }
        if (pCaster == g_pWorldController->GetMobilePlayer()) {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicInvalidTarget), 0, true);
        }
        pInstance->m_fCumulativeMagnitude = 0.0f;
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
    } else if (iChange == 0) {
        if (pVictim->m_cActorType != 0 || !pVictim->IsDyingOrDeadAnim()) return;
        if (pInstance->m_fCumulativeMagnitude != 1.0f) return;
        if (pCaster->GetActorBase()->m_kInventory.TrapSoul(pVictim)) {
            if (g_pVFXSoulTrap) {
                PlaySpellVFX(pSource, 1.0f, *pVictim->GetReferencePosition(), pInstance->m_pTarget, 0, g_pVFXSoulTrap, iEffectIndex, 0);
            }
            EFFECT_SOUND(pInstance->m_pTarget, "conjuration hit")
        }
        pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
    }
}

// Disintegrate Weapon (effect 37): wears down an NPC's readied weapon and
// unequips it once it breaks. Any other target retires the effect. The
// resistance passed is Sanctuary's, as in the original.
SPELL_EFFECT(SpellEffectDisintegrateWeapon) {
    if (pInstance->m_pTarget->m_pBaseObject->IsActorInstance()
        && (ObjectType(pInstance->m_pTarget->m_pBaseObject) == OBJECT_TYPE_NPC_CLONE
            || ObjectType(pInstance->m_pTarget->m_pBaseObject) == OBJECT_TYPE_NPC)) {
        Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
        if (pInstance->m_apCreatedData[0] || pInstance->m_iState >= MAGIC_EFFECT_STATE_ENDING
            || ((pInstance->m_apCreatedData[0] = EquipmentStack::CanonicalCopy(Target(pInstance)->m_pReadiedWeapon)) != 0
                && pInstance->m_apCreatedData[0]->m_pItemData)) {
            if (pInstance->m_apCreatedData[0] && pInstance->m_apCreatedData[0]->m_pItemData) {
                CHANGE_VALUE(false, &pInstance->m_apCreatedData[0]->m_pItemData->m_iCondition, typeid(int), EFFECT_ATTRIBUTE_SANCTUARY);
            } else {
                CHANGE_VALUE(false, 0, typeid(void), EFFECT_ATTRIBUTE_SANCTUARY);
            }
            if (pInstance->m_apCreatedData[0] && pInstance->m_apCreatedData[0]->m_pItemData && pInstance->m_apCreatedData[0]->m_pItemData->m_iCondition < 1) {
                pInstance->m_apCreatedData[0]->m_pItemData->m_iCondition = 0;
                pActor->UnequipItem(pInstance->m_apCreatedData[0]->m_pObject, true, (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject(), true,
                                    pInstance->m_apCreatedData[0]->m_pItemData);
                pInstance->m_apCreatedData[0] = 0;
                pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
            }
            return;
        }
    }
    pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
}

// Sun Damage (effect 135): the magnitude scaled by how strongly the sun burns.
// NOT MATCHING YET (0x00464bb0): the original compares the stored product with
// 0 and pops it, then reloads fDamage for both arms; VC6 keeps it on the FPU
// stack (fcom, or fld st(0) with the assignment inside the condition). Tried:
// the absolute value as a ternary, inline helpers by value and by reference,
// if/else with returns, a bool local, and reads through a pointer.
SPELL_EFFECT(SpellEffectSunDamage) {
    float fDamage = 0.0f;
    CHANGE_VALUE(false, &fDamage, typeid(float), NO_RESIST_ATTRIBUTE);
    MobileActor* pMobile = Target(pInstance);
    fDamage *= g_pWorldController->m_pWeatherController->CalcSunDamageScalar();
    if (!(fDamage > 0.0f ? fDamage < 0.001f : -fDamage < 0.001f)) {
        ModStatisticByEffect(&pMobile->m_kHealth, fDamage, false, false, false);
        pMobile->TakeDamage(fDamage, false);
    }
}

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

SPELL_EFFECT(SpellEffectCommandCreature) { TriggerCommandEvent(pSource, fDeltaTime, pInstance, iEffectIndex, 0); }
SPELL_EFFECT(SpellEffectCommandHumanoid) { TriggerCommandEvent(pSource, fDeltaTime, pInstance, iEffectIndex, 1); }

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

// Only works on NPCs other than the player. The magnitude raises the
// disposition, capped at 100: the part over the cap is kept in the cumulative
// magnitude and handed back when the effect takes its points away. The static
// is set up from the first target's disposition and never read.
SPELL_EFFECT(SpellEffectCharm) {
    MobileActor* pTarget = Target(pInstance);
    if (!pTarget->m_cActorType || pTarget == g_pWorldController->GetMobilePlayer()) {
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        return;
    }
    static Statistic s_kDisposition((float)((MobileNPC*)Target(pInstance))->GetDisposition());
    int iDelta = 0;
    if (!SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true,
                          (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1,
                          &iDelta, typeid(int), EFFECT_ATTRIBUTE_RESIST_MAGICKA, 0))
        return;
    int iDisposition = ((MobileNPC*)Target(pInstance))->GetDisposition() + iDelta;
    if (iDisposition > 100) {
        iDelta += 100 - iDisposition;
        pInstance->m_fCumulativeMagnitude = iDisposition - 100.0f;
    }
    if (iDelta < 0 && pInstance->m_fCumulativeMagnitude != 0.0f) iDelta += (int)pInstance->m_fCumulativeMagnitude;
    ((MobileNPC*)pInstance->m_pTarget->GetAttachedMobileObject())->ModInstanceDisposition(iDelta);
}

// Plays the clothes sound at an actor; this effect's warning says "reference".
#define CLOTHES_SOUND(pReference, pcSound) \
    if ((pReference) && ObjectType(pReference) != OBJECT_TYPE_REFERENCE) {   \
        ReportWarning("SpellEffect adding sound '" pcSound "' for invalid reference!"); \
    } \
    g_pDataHandler->AddSoundById(pcSound, (pReference), 0, \
        g_pWorldController->m_pAudioController->m_ucVolumeEffects * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250, 1.0f, 0);

// Extra Spell (effect 126), unused by the game: an NPC other than the player
// takes off up to seven pieces of armour and clothing, and puts them back on
// when the effect takes its points away.
SPELL_EFFECT(SpellEffectExtraSpell) {
    int iValue = 0;
    GATHER_VALUE(iValue);
    MobileActor* pMobile = Target(pInstance);
    Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
    if (iValue > 0) {
        if (!pMobile || pMobile == g_pWorldController->GetMobilePlayer() || ObjectType(pActor) != OBJECT_TYPE_NPC) return;
        IteratedList::Node* pNode = pActor->m_kEquipment.GetFirst();
        if (!pNode) return;
        int iCount = 0;
        EquipmentStack** ppSlot = pInstance->m_apStacks;
        while (pNode) {
            if (iCount >= 7) break;
            EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
            if (pStack && ((Object*)pStack->m_pObject)->GetType()) {
                int iType = pStack->m_pObject->m_kObjectType.Get();
                if (iType == OBJECT_TYPE_ARMOR || iType == OBJECT_TYPE_CLOTHING) {
                    *ppSlot = EquipmentStack::CanonicalCopy(pStack);
                    iCount++;
                    ppSlot++;
                    pActor->UnequipItem(pStack->m_pObject, true, pMobile, true, pStack->m_pItemData);
                }
            }
            pNode = pActor->m_kEquipment.GetNext();
        }
        if (iCount <= 0) return;
        CLOTHES_SOUND(pMobile->m_pReference, "Item Clothes Down")
    } else if (iValue < 0) {
        if (!pMobile || pMobile == g_pWorldController->GetMobilePlayer() || ObjectType(pActor) != OBJECT_TYPE_NPC) return;
        int iCount = 0;
        EquipmentStack** ppSlot = pInstance->m_apStacks;
        for (int i = 7; i; i--, ppSlot++) {
            if (*ppSlot) {
                pMobile->WearItem((*ppSlot)->m_pObject, (*ppSlot)->m_pItemData, false, true);
                delete *ppSlot;
                *ppSlot = 0;
                iCount++;
            }
        }
        if (iCount <= 0) return;
        CLOTHES_SOUND(pMobile->m_pReference, "Item Clothes Up")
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

// The bound weapon effects: the weapon comes when the effect starts and goes
// when it ends. A target that is not the player and is dying has its model
// reloaded.
void TriggerSpellBoundWeaponEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance,
                                  int iEffectIndex, const char* pcWeaponID) {
    int iChange = 0;
    CHANGE_VALUE(false, &iChange, typeid(int), NO_RESIST_ATTRIBUTE);
    if (iChange < 0) {
        EquipBoundWeapon(pInstance, pcWeaponID);
    } else if (iChange > 0) {
        RemoveBoundWeapon(pInstance);
        if (Target(pInstance) && (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject() != g_pWorldController->GetMobilePlayer()
            && Target(pInstance)->IsDyingOrDeadAnim()) {
            pInstance->m_pTarget->m_pBaseObject->ReloadModel();
        }
    }
}

// The summon effects. The summoned reference is kept in the created data;
// the effect ends early once the creature is dying.
void TriggerSpellSummonEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance,
                             int iEffectIndex, const char* pcCreatureID) {
    int iChange = 0;
    CHANGE_VALUE(false, &iChange, typeid(int), NO_RESIST_ATTRIBUTE);
    if (iChange < 0) {
        SummonCreature(pSource, pInstance, iEffectIndex, pcCreatureID);
    } else if (iChange > 0) {
        UnsummonCreature(pSource, pInstance, iEffectIndex);
    } else if (pInstance->m_apCreatedData[0] && pInstance->m_apCreatedData[0]->m_pObject) {
        MobileActor* pSummon = (MobileActor*)((Reference*)pInstance->m_apCreatedData[0]->m_pObject)->GetAttachedMobileObject();
        if (pSummon && pSummon->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) {
            pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
        }
    }
}

// Lives apart from RemoveCreatedItem (spell_effects_bound.cpp), its caller,
// which the original does not inline it into.
void RemoveItemFromReference(Reference* pReference, BaseObject* pItem, ItemData* pItemData, bool bDeleteItemData) {
    Actor* pActor = (Actor*)pReference->m_pBaseObject;
    MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
    if (pActor->m_kInventory.Contains(pItem)) {
        pActor->UnequipItem(pItem, true, pMobile, true, pItemData);
        pActor->m_kInventory.RemoveItemCount(pMobile, pItem, pItemData, 1, bDeleteItemData);
        if (pMobile == g_pWorldController->GetMobilePlayer()) {
            InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pItem, pItemData, 2);
            if (pTile) g_pWorldController->m_pInventoryData->RemoveTile(pTile, true);
        }
    }
    if (bDeleteItemData && pItemData) delete pItemData;
}
