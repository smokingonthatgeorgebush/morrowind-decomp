// TES3::MobileActor: an actor's simulated state (movement, fatigue, the
// readied weapon and spell, the magic effects on it).
#include <stdlib.h>
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/magic_instance.h>
#include <game/misc_item.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/water_controller.h>
#include <game/spell_list.h>
#include <game/weapon.h>
#include <game/world_controller.h>
#include <game/ui.h>

extern int DAT_0078b0a8[];         // per animation group: 2 = a creature attack

// Active in the simulation, and its reference not disabled.
bool MobileActor::IsActive() {
    bool bActive = (m_uiActorFlags >> 2) & 1;
    if (bActive && m_pReference) {
        bool bDisabled = (m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

// The player falls back on the current cell.
Cell* MobileActor::GetCell() {
    ReferenceList* pList = m_pReference->GetOwningCollection();
    Cell* pCell = 0;
    if (pList) pCell = pList->m_pCell;
    if (!pCell && this == g_pWorldController->GetMobilePlayer()) return g_pDataHandler->GetCurrentCell();
    return pCell;
}

float MobileActor::GetBootsWeight() {
    float fWeight = 0.0f;
    Actor* pActor = m_pReference ? (Actor*)m_pReference->m_pBaseObject : NULL;
    if (pActor == NULL) return 0.0f;
    EquipmentStack* pStack = pActor->GetEquippedClothingBySlot(CLOTHING_SLOT_SHOES);
    if (pStack) fWeight = pStack->m_pObject->GetWeight();
    return fWeight;
}

float MobileActor::CalculateRunSpeed() {
    float fWalkSpeed = CalculateWalkSpeed();
    float fAthletics = GetSkillValue(SKILL_ATHLETICS);
    float fBonus = g_pWorldController->GetFloatGameSetting(GMST_fAthleticsRunBonus) * fAthletics * 0.01f;
    return (g_pWorldController->GetFloatGameSetting(GMST_fBaseRunMultiplier) + fBonus) * fWalkSpeed;
}

float MobileActor::CalculateSwimSpeed() {
    float fWalk = CalculateWalkSpeed();
    float fSpeed = fWalk * (m_aiEffectAttributes[EFFECT_ATTRIBUTE_SWIFT_SWIM] * 0.01f + 1.0f);
    float fAthletics = GetSkillValue(SKILL_ATHLETICS);
    float fBonus = g_pWorldController->GetFloatGameSetting(GMST_fSwimRunAthleticsMult) * fAthletics * 0.01f;
    return (g_pWorldController->GetFloatGameSetting(GMST_fSwimRunBase) + fBonus) * fSpeed;
}

// Levitation adds to speed; the result is scaled between the fly speed
// settings and slowed by encumbrance, never below zero.
float MobileActor::CalculateFlySpeed() {
    float fSpeed = m_akAttributes[4].GetCurrent() * 0.01f;   // speed
    int iLevitate = m_aiEffectAttributes[EFFECT_ATTRIBUTE_LEVITATE];
    if (iLevitate > 0) fSpeed += iLevitate * 0.01f;
    float fFly = g_pWorldController->GetFloatGameSetting(GMST_fMinFlySpeed);
    float fMax = g_pWorldController->GetFloatGameSetting(GMST_fMaxFlySpeed);
    fFly = (fMax - g_pWorldController->GetFloatGameSetting(GMST_fMinFlySpeed)) * fSpeed + fFly;
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    float fResult = (1.0f - g_pWorldController->GetFloatGameSetting(GMST_fEncumberedMoveEffect) * fEncumbrance) * fFly;
    if (fResult < 0.0f) fResult = 0.0f;
    return fResult;
}

void MobileActor::CalcDerivedStats(Statistic* pChanged) {
    if (!pChanged || pChanged == &m_akAttributes[ATTRIBUTE_INTELLIGENCE] || pChanged == &m_kMagickaMultiplier) {
        float fRatio = m_kMagicka.GetNormalized();
        m_kMagicka.SetBase(m_akAttributes[ATTRIBUTE_INTELLIGENCE].GetCurrent() * m_kMagickaMultiplier.GetCurrent());
        m_kMagicka.SetCurrentCapped(m_kMagicka.GetBase() * fRatio, false);
        if (m_cActorType == 2) {
            float fBase = m_kMagicka.GetBase();
            float fCurrent = m_kMagicka.GetCurrent();
            UI_UpdateFillBar(g_idMenuStat_magic_fillbar, fCurrent, fBase);
        }
    }
    if (!pChanged || pChanged == &m_akAttributes[ATTRIBUTE_STRENGTH]) {
        m_kEncumbrance.SetBase(m_akAttributes[ATTRIBUTE_STRENGTH].GetCurrent() * g_pWorldController->GetFloatGameSetting(GMST_fEncumbranceStrMult));
        if (m_cActorType == 2) UI_UpdateEncumbrance();
    }
    if (!pChanged || pChanged == &m_akAttributes[ATTRIBUTE_STRENGTH] || pChanged == &m_akAttributes[ATTRIBUTE_ENDURANCE] ||
        pChanged == &m_akAttributes[ATTRIBUTE_AGILITY] || pChanged == &m_akAttributes[ATTRIBUTE_WILLPOWER]) {
        float fRatio = m_kFatigue.GetNormalized();
        m_kFatigue.SetBase(m_akAttributes[ATTRIBUTE_WILLPOWER].GetCurrent() + m_akAttributes[ATTRIBUTE_ENDURANCE].GetCurrent() +
                           m_akAttributes[ATTRIBUTE_STRENGTH].GetCurrent() + m_akAttributes[ATTRIBUTE_AGILITY].GetCurrent());
        m_kFatigue.SetCurrentCapped(m_kFatigue.GetBase() * fRatio, false);
        if (m_cActorType == 2) {
            float fBase = m_kFatigue.GetBase();
            float fCurrent = m_kFatigue.GetCurrent();
            UI_UpdateFillBar(g_idMenuStat_fatigue_fillbar, fCurrent, fBase);
        }
    }
}

bool MobileActor::IsKnockedDown() {
    if (m_kActionData.m_ucAnimStateAttack == 14) return true;
    if (m_kActionData.m_ucAnimStateAttack == 1 && m_kActionData.m_ucAnimGroupCurrentAction == 0x22) return true;
    return false;
}

bool MobileActor::IsKnockedOut() {
    if (m_kActionData.m_ucAnimStateAttack == 15) return true;
    if (m_kActionData.m_ucAnimStateAttack == 1 && m_kActionData.m_ucAnimGroupCurrentAction == 0x23) return true;
    return false;
}

bool MobileActor::IsNotKnockedDownOrOut() {
    if (m_kFatigue.GetCurrent() < 0.0f || IsKnockedDown() || IsKnockedOut()) return false;
    return true;
}

float MobileActor::GetFatigueTerm() {
    float fMax = g_pWorldController->GetFloatGameSetting(GMST_fFatigueBase);
    float fFraction = 1.0f - m_kFatigue.GetNormalized();
    float fTerm = fMax - g_pWorldController->GetFloatGameSetting(GMST_fFatigueMult) * fFraction;
    if (fTerm < 0.0f) fTerm = 0.0f;
    return fTerm;
}

void MobileActor::ApplyJumpFatigueCost() {
    float fJumpBase = g_pWorldController->GetFloatGameSetting(GMST_fFatigueJumpBase);
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    float fCost = fJumpBase + g_pWorldController->GetFloatGameSetting(GMST_fFatigueJumpMult) * fEncumbrance;
    ModFatigue(-fCost, 1);
}

void MobileActor::UnreadyWeapon() {
    if (m_kActionData.m_pNockedProjectile) {
        delete m_kActionData.m_pNockedProjectile;
        m_kActionData.m_pNockedProjectile = 0;
    }
    m_uiActorFlags &= ~MOBILE_FLAG_WEAPON_DRAWN;
    if (m_pReference && !g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) m_pReference->DetachWeaponNodes(true);
}

float MobileActor::GetFacingOffsetByDegrees(float fValue) {
    return GetFacing() + fValue * 0.017453292f;
}

bool MobileActor::IsWeaponAnimNotCreatureAttack() { return DAT_0078b0a8[GetReadiedWeaponAnimationGroup()] != 2 ? true : false; }

// NOT MATCHING YET (0x00529540): the first, inlined GetCell is only tested,
// without keeping the cell in a register as ours does.
// Retried with an inline bool helper around the first test (144 bytes).
bool MobileActor::GetBasePositionIsUnderwater() {
    if (GetCell()) {
        Cell* pCell = GetCell();
        if ((pCell->m_uiCellFlags & 2) && GetCurrentWaterLevel() > m_pReference->m_kPosition.z) return true;
    }
    return false;
}

// The combo's own type is ignored: it is worked out from the object.
void MobileActor::SetCurrentMagicFromSourceCombo(MagicSourceCombo kSource) {
    if (!kSource.m_pGeneric) {
        memset(&m_kCurrentSpell, 0, sizeof(m_kCurrentSpell));
        return;
    }
    switch (kSource.m_pGeneric->m_kObjectType.Get()) {
    case 0x4C455053:   // SPEL
        m_kCurrentSpell.Set(kSource.m_pGeneric, MAGIC_SOURCE_SPELL);
        break;
    case 0x48434E45:   // ENCH
        m_kCurrentSpell.Set(kSource.m_pGeneric, MAGIC_SOURCE_ENCHANTMENT);
        break;
    case 0x48434C41:   // ALCH
        m_kCurrentSpell.Set(kSource.m_pGeneric, MAGIC_SOURCE_ALCHEMY);
        break;
    }
}

void MobileActor::SetCurrentMagicFromSpell(Spell* pSpell) {
    if (!pSpell) {
        memset(&m_kCurrentSpell, 0, sizeof(m_kCurrentSpell));
        return;
    }
    m_kCurrentSpell.m_ucSourceType = MAGIC_SOURCE_SPELL;
    m_kCurrentSpell.m_pSpell = pSpell;
}

IteratedList* MobileActor::GetCombatSpellList() {
    SpellList* pList = GetSpellList();
    if (pList) return &pList->m_kList;
    return 0;
}

int MobileActor::GetGoldHeld() {
    int iGold = 0;
    Inventory* pInventory = &((Actor*)m_pReference->m_pBaseObject)->m_kInventory;
    if (pInventory) {
        ItemStack* pStack = pInventory->FindItemStack(g_akGoldData[0].m_pObject);
        if (pStack) iGold = abs(pStack->m_iCount);
    }
    return iGold;
}

void MobileActor::RetireMagic() { g_pWorldController->m_pMagicInstanceController->RetireMagicCastByReference(m_pReference); }

void MobileActor::RemoveEquippedConstantEffectEnchs() {
    if (m_pReference && m_pReference->m_pBaseObject) {
        IteratedList* pList = &((Actor*)m_pReference->m_pBaseObject)->m_kEquipment;
        for (IteratedList::Node* p = pList->GetFirst(); p; p = pList->GetNext()) {
            EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
            if (pStack) {
                Enchantment* pEnchantment = pStack->m_pObject->GetEnchantment();
                if (pEnchantment && pEnchantment->m_ucCastType == ENCHANTMENT_CAST_CONSTANT) {
                    g_pWorldController->m_pMagicInstanceController->RetireItemConstantEffect(pStack->m_pItemData);
                }
            }
        }
    }
}

bool MobileActor::IsAffectedBySpell(Spell* pSpell) {
    for (ActiveMagicEffectNode* p = m_kActiveMagicEffects.m_pHead->m_pNext; p != m_kActiveMagicEffects.m_pHead; p = p->m_pNext) {
        MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(p->m_kData.m_uiMagicInstanceSerial);
        if (pInstance && pInstance->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL && pInstance->m_kSourceCombo.m_pSpell == pSpell) return true;
    }
    return false;
}

bool MobileActor::IsAffectedByEnchantment(Enchantment* pEnchantment) {
    for (ActiveMagicEffectNode* p = m_kActiveMagicEffects.m_pHead->m_pNext; p != m_kActiveMagicEffects.m_pHead; p = p->m_pNext) {
        MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(p->m_kData.m_uiMagicInstanceSerial);
        if (pInstance && pInstance->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT && pInstance->m_kSourceCombo.m_pEnchantment == pEnchantment) return true;
    }
    return false;
}

bool MobileActor::IsAffectedByAlchemy(Alchemy* pAlchemy) {
    for (ActiveMagicEffectNode* p = m_kActiveMagicEffects.m_pHead->m_pNext; p != m_kActiveMagicEffects.m_pHead; p = p->m_pNext) {
        MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(p->m_kData.m_uiMagicInstanceSerial);
        if (pInstance && pInstance->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ALCHEMY && pInstance->m_kSourceCombo.m_pAlchemy == pAlchemy) return true;
    }
    return false;
}

// Corprus (effect 0x84), or a blight or common disease spell.
bool MobileActor::IsDiseased() {
    bool bDiseased = false;
    ActiveMagicEffectNode* p = m_kActiveMagicEffects.m_pHead->m_pNext;
    if (p != m_kActiveMagicEffects.m_pHead) {
        for (;;) {
            if (p->m_kData.m_sMagicEffectID == 0x84) bDiseased = true;
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(p->m_kData.m_uiMagicInstanceSerial);
            if (pInstance && pInstance->m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL &&
                pInstance->m_kSourceCombo.m_pSpell->m_cCastType >= SPELL_CAST_BLIGHT &&
                pInstance->m_kSourceCombo.m_pSpell->m_cCastType <= SPELL_CAST_DISEASE) return true;
            if (bDiseased) break;
            p = p->m_pNext;
            if (p == m_kActiveMagicEffects.m_pHead) break;
        }
    }
    return bDiseased;
}

float MobileActor::GetWeaponSpeed() {
    if (m_pReadiedWeapon) return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_fSpeed;
    return 1.0f;
}

int MobileActor::IsAttackingOrCasting() {
    int iState = m_kActionData.m_ucAnimStateAttack;
    if (iState == 2 || iState == 3 || iState == 4 || iState == 5 || iState == 6 || iState == 7 || iState == 10 ||
        iState == 11 || iState == 16) return 1;
    return 0;
}

// Memberwise, skipping the padding.
ActionData& ActionData::operator=(const ActionData& kOther) {
    m_sFightAttrCombatChange = kOther.m_sFightAttrCombatChange;
    m_sDispositionCombatChange = kOther.m_sDispositionCombatChange;
    m_fAttackSwing = kOther.m_fAttackSwing;
    m_fSwingTimer = kOther.m_fSwingTimer;
    m_fPhysicalDamage = kOther.m_fPhysicalDamage;
    m_cAIBehaviorState = kOther.m_cAIBehaviorState;
    m_ucAnimStateAttack = kOther.m_ucAnimStateAttack;
    m_ucBlockingState = kOther.m_ucBlockingState;
    m_ucAnimGroupStunEffect = kOther.m_ucAnimGroupStunEffect;
    m_ucPhysicalAttackType = kOther.m_ucPhysicalAttackType;
    m_ucAnimSectionCurrentAction = kOther.m_ucAnimSectionCurrentAction;
    m_ucAnimGroupCurrentAction = kOther.m_ucAnimGroupCurrentAction;
    m_ucAnimGroupBlocking = kOther.m_ucAnimGroupBlocking;
    m_asQuantizedHitAngle[0] = kOther.m_asQuantizedHitAngle[0];
    m_asQuantizedHitAngle[1] = kOther.m_asQuantizedHitAngle[1];
    m_asQuantizedHitAngle[2] = kOther.m_asQuantizedHitAngle[2];
    m_sRescaledFacingBeforeCombat = kOther.m_sRescaledFacingBeforeCombat;
    m_pTarget = kOther.m_pTarget;
    m_pHitTarget = kOther.m_pHitTarget;
    m_usLastBarterHoursPassed = kOther.m_usLastBarterHoursPassed;
    m_pStolenFromFactionOrNPC = kOther.m_pStolenFromFactionOrNPC;
    m_bAttackWasBlocked = kOther.m_bAttackWasBlocked;
    m_pNockedProjectile = kOther.m_pNockedProjectile;
    m_sCountAIPackages = kOther.m_sCountAIPackages;
    m_kUnknown3C = kOther.m_kUnknown3C;
    m_kUnknown48 = kOther.m_kUnknown48;
    m_kLastPositionBeforeCombat = kOther.m_kLastPositionBeforeCombat;
    m_kWalkDestination = kOther.m_kWalkDestination;
    m_fLastWitnessedCrimeTimestamp = kOther.m_fLastWitnessedCrimeTimestamp;
    return *this;
}

void MobileActor::ForceSpellCast(MobileActor* pTarget) {
    if (!m_cUnknownC0 && m_kActionData.m_ucAnimStateAttack != 0x13 && m_kActionData.m_ucAnimStateAttack != 0x12) {
        int iState = m_kActionData.m_cAIBehaviorState;
        if (iState != 5 && iState != 3 && iState != 9 && iState != 6 && iState != 0x10) {
            m_kActionData.m_kLastPositionBeforeCombat = m_pReference->m_kPosition;
            m_kActionData.m_sRescaledFacingBeforeCombat = (short)(GetFacing() * 5119.0f);
            m_kActionBeforeCombat = m_kActionData;
        }
    }
    if (pTarget) m_kActionData.m_pTarget = pTarget;
    m_kActionData.m_cAIBehaviorState = 0x10;
}
