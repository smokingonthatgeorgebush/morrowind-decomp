// CombatSession: deciding what to do next.
#include <game/actor.h>
#include <game/attack_state.h>
#include <game/combat_session.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/world_controller.h>

// The magic effects weighed here, by their MWSE names.
enum CombatEffect {
    EFFECT_RESTORE_HEALTH = 75,
    EFFECT_FORTIFY_HEALTH = 80,
    EFFECT_ABSORB_HEALTH = 86,
    EFFECT_BOUND_DAGGER = 120,
    EFFECT_BOUND_LONGSWORD = 121,
    EFFECT_BOUND_MACE = 122,
    EFFECT_BOUND_BATTLE_AXE = 123,
    EFFECT_BOUND_SPEAR = 124,
    EFFECT_BOUND_LONGBOW = 125,
    EFFECT_BOUND_CUIRASS = 127,
    EFFECT_BOUND_HELM = 128,
    EFFECT_BOUND_BOOTS = 129,
    EFFECT_BOUND_SHIELD = 130,
    EFFECT_BOUND_GLOVES = 131
};

// Whether any of the spell's effects is cast on a target.
static inline bool HasTargetEffect(Spell* pSpell) {
    for (int i = 0; i < 8; i++) {
        if (pSpell->m_akEffects[i].m_cRangeType == 2 && pSpell->m_akEffects[i].m_sEffectID != -1) return true;
    }
    return false;
}

static inline bool IsSameItem(const EquipmentStack* pFirst, const EquipmentStack* pSecond) {
    return pFirst && pSecond && pFirst->m_pObject && pSecond->m_pObject && pFirst->m_pObject == pSecond->m_pObject
        && pFirst->m_pItemData == pSecond->m_pItemData;
}

void CombatSession::DetermineNextAction() {   // 0x00538f00
    int iAction = COMBAT_ACTION_UNDECIDED;
    if (m_pActor->GetFlagWerewolf()) {
        iAction = COMBAT_ACTION_HAND_TO_HAND;
    } else {
        m_bUnknown04 = false;
        m_pBestSpell = 0;
        m_pBestPotion = 0;
        m_fBestSpellWeight = 0.0f;
        float fSpell = 0.0f;
        if (m_cHasPotions) {
            ConsiderSummonPotions();
            if (m_fBestSpellWeight != 0.0f) {
                m_pActor->SetCurrentMagicFromSpell(m_pBestSpell);
                m_iSelectedAction = COMBAT_ACTION_SUMMON;
                return;
            }
            m_fBestPotionWeight = 0.0f;
            if (m_pActor->GetItemStacks()->m_uiCount) {
                ConsiderCombatPotions();
                if (m_pActor->m_kHealth.GetNormalized() < 0.5f) {
                    ChooseAlchemyWithEffect(EFFECT_ABSORB_HEALTH);
                    ChooseAlchemyWithEffect(EFFECT_FORTIFY_HEALTH);
                    ChooseAlchemyWithEffect(EFFECT_RESTORE_HEALTH);
                }
                ConsiderFatiguePotions();
                ConsiderRestorePotions();
                ConsiderCurePotions();
                ConsiderTargetPotions();
            }
            if (m_fBestPotionWeight != 0.0f) {
                m_iSelectedAction = COMBAT_ACTION_USE_POTION;
                return;
            }
        }
        if (m_cHasEnchantedItems && RateEnchantedItems() != 0.0f) {
            m_iSelectedAction = COMBAT_ACTION_USE_ENCHANTED_ITEM;
            return;
        }
        if (m_cHasSpells) {
            if (TES3_Rand(0) % 100 < 33 && m_kSpells.size() && m_pActor->m_kMagicka.GetCurrent() != 0.0f) {
                if (m_pActor->m_kHealth.GetNormalized() < 0.5f) {
                    WeighSpellsWithEffect(EFFECT_ABSORB_HEALTH);
                    WeighSpellsWithEffect(EFFECT_FORTIFY_HEALTH);
                    WeighSpellsWithEffect(EFFECT_RESTORE_HEALTH);
                }
                ConsiderFatigueSpells();
                ConsiderRestoreSpells();
                ConsiderCureSpells();
                ConsiderTargetSpells();
                if (m_fBestSpellWeight != 0.0f) {
                    m_pActor->SetCurrentMagicFromSpell(m_pBestSpell);
                    m_iSelectedAction = COMBAT_ACTION_CAST_ON_SELF;
                    return;
                }
            }
            ConsiderSummonSpells();
            if (m_fBestSpellWeight != 0.0f) {
                m_pActor->SetCurrentMagicFromSpell(m_pBestSpell);
                m_iSelectedAction = COMBAT_ACTION_SUMMON;
                return;
            }
            WeighSpellsWithEffect(EFFECT_BOUND_DAGGER);
            WeighSpellsWithEffect(EFFECT_BOUND_LONGSWORD);
            WeighSpellsWithEffect(EFFECT_BOUND_MACE);
            WeighSpellsWithEffect(EFFECT_BOUND_BATTLE_AXE);
            WeighSpellsWithEffect(EFFECT_BOUND_SPEAR);
            WeighSpellsWithEffect(EFFECT_BOUND_LONGBOW);
            WeighSpellsWithEffect(EFFECT_BOUND_CUIRASS);
            WeighSpellsWithEffect(EFFECT_BOUND_HELM);
            WeighSpellsWithEffect(EFFECT_BOUND_BOOTS);
            WeighSpellsWithEffect(EFFECT_BOUND_SHIELD);
            WeighSpellsWithEffect(EFFECT_BOUND_GLOVES);
            if (m_fBestSpellWeight != 0.0f) {
                m_pActor->SetCurrentMagicFromSpell(m_pBestSpell);
                m_iSelectedAction = COMBAT_ACTION_CAST_ON_SELF;
                return;
            }
            fSpell = RateAttackSpells();
        }
        float fFlee = RateFleeing();
        if (fFlee < 100.0f) fFlee = 0.0f;
        float fWeapon = SelectWeapon();
        if (m_pSelectedWeapon && fWeapon > fSpell && fWeapon > fFlee) {
            iAction = ((Weapon*)m_pSelectedWeapon->m_pObject)->m_cWeaponType >= 9 ? COMBAT_ACTION_MARKSMAN : COMBAT_ACTION_MELEE;
            if (!IsSameItem(m_pSelectedWeapon, m_pActor->m_pReadiedWeapon)) {
                if (m_pActor->GetFlagWeaponDrawn()) m_pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_UNREADYING_WEAPON;
                else m_pActor->WearItem(m_pSelectedWeapon->m_pObject, m_pSelectedWeapon->m_pItemData, false, false);
            }
            if (!m_pActor->m_pReadiedShield) {
                SelectShield(m_pSelectedWeapon);
                if (m_pSelectedShield) m_pActor->WearItem(m_pSelectedShield->m_pObject, m_pSelectedShield->m_pItemData, false, false);
            }
        }
        if (m_pBestSpell && fSpell > fWeapon && fSpell > fFlee) {
            if (HasTargetEffect(m_pBestSpell)) iAction = COMBAT_ACTION_CAST_ON_TARGET;
            else iAction = COMBAT_ACTION_CAST_ON_TOUCH;
            if (m_pBestSpell != m_pActor->m_kCurrentSpell.m_pSpell) m_pActor->SetCurrentMagicFromSpell(m_pBestSpell);
        } else {
            m_pActor->SetCurrentMagicFromSpell(0);
        }
        if ((fFlee > fWeapon && fFlee > fSpell)
            || (fFlee > 100.0f
                && ((g_pWorldController->GetMobilePlayer()->IsKnownWerewolf() && m_pActor->m_cActorType != 0)
                    || g_pWorldController->GetMobilePlayer()->GetFlagWerewolf()))) {
            iAction = COMBAT_ACTION_FLEE;
        } else {
            if (iAction == COMBAT_ACTION_UNDECIDED) iAction = COMBAT_ACTION_HAND_TO_HAND;
            if (iAction == COMBAT_ACTION_HAND_TO_HAND && m_pActor->m_kActiveMagicEffects.m_uiCount) {
                ActiveMagicEffectList& kEffects = m_pActor->m_kActiveMagicEffects;
                for (ActiveMagicEffectNode* p = kEffects.m_pHead->m_pNext; p != kEffects.m_pHead; p = p->m_pNext) {
                    if (p->m_kData.m_bIsIllegalSummon) {
                        iAction = COMBAT_ACTION_FLEE;
                        break;
                    }
                }
            }
        }
    }
    m_iSelectedAction = iAction;
}
