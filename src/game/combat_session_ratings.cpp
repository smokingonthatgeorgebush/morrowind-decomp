// CombatSession: rating the ways to fight the target, and running from it.
#include <game/actor.h>
#include <game/combat_session.h>
#include <game/item_data.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/world_controller.h>

float __cdecl GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70

static inline bool HasEffectWithFlag(const Effect* pEffects, unsigned int uiFlag) {
    for (int i = 0; i < 8; i++) {
        short sEffectID = pEffects[i].m_sEffectID;
        if (sEffectID != -1 && (g_auiEffectFlags[sEffectID] & uiFlag)) return true;
    }
    return false;
}

static inline bool HasEffectWithFlag(Spell* pSpell, unsigned int uiFlag) {
    for (int i = 0; i < 8; i++) {
        short sEffectID = pSpell->m_akEffects[i].m_sEffectID;
        if (sEffectID != -1 && (g_auiEffectFlags[sEffectID] & uiFlag)) return true;
    }
    return false;
}

static inline bool IsCastOnTarget(Spell* pSpell) {
    for (int i = 0; i < 8; i++) {
        if (pSpell->m_akEffects[i].m_cRangeType == 2 && pSpell->m_akEffects[i].m_sEffectID != -1) return true;
    }
    return false;
}

static inline MobileActor* GetActor(CombatSession* pSession) { return pSession->m_pActor; }

// Three times the enchantment's capacity, or five when it goes for an
// attribute. The item must have the charge, and the target not be under its
// effects already.
float CombatSession::RateEnchantedItems() {   // 0x00538940
    float fBest = 0.0f;
    MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
    if (!pTarget) return 0.0f;
    IteratedList* pStacks = m_pActor->GetItemStacks();
    if (!pStacks->m_uiCount) return 0.0f;
    IteratedList::Node* pCursor = pStacks->m_pCursor;
    for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (!pStack) continue;
        Enchantment* pEnchantment = pStack->m_pObject->GetEnchantment();
        if (!pEnchantment) continue;
        m_cHasEnchantedItems = 1;
        if (!pTarget->IsAffectedByEnchantment(pEnchantment) && pEnchantment->m_ucCastType != ENCHANTMENT_CAST_CONSTANT
            && pEnchantment->m_ucCastType != ENCHANTMENT_CAST_ON_STRIKE) {
            float fCharge = (float)pEnchantment->m_usMaxCharge;
            if (!pStack->m_pVariables || fCharge <= pStack->m_pVariables->m_pData[0]->m_fCharge) {
                if (HasEffectWithFlag(pEnchantment->m_akEffects, EFFECT_FLAG_HARMFUL)
                    && !HasEffectWithFlag(pEnchantment->m_akEffects, EFFECT_FLAG_UNREFLECTABLE)) {
                    float fRating =
                        (HasEffectWithFlag(pEnchantment->m_akEffects, EFFECT_FLAG_TARGET_ATTRIBUTE) ? 5.0f : 3.0f) * fCharge;
                    if (fRating >= fBest) {
                        fBest = fRating;
                        m_pBestPotion = pStack;
                    }
                }
            }
        }
    }
    pStacks->m_pCursor = pCursor;
    if (m_cHasEnchantedItems == -1) m_cHasEnchantedItems = 0;
    return fBest;
}

// Cost times the chance to cast it. Powers never win: their rating is worked
// out and thrown away. A spell cast at a target who is swimming rates 0.
float CombatSession::RateAttackSpells() {   // 0x00538b80
    float fBest = 0.0f;
    MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
    if (!pTarget) return 0.0f;
    if (!m_kSpells.size()) return 0.0f;
    float fMagicka = m_pActor->m_kMagicka.GetCurrent();
    if (fMagicka == 0.0f) return 0.0f;
    m_pBestSpell = 0;
    float fTouchMult = g_pWorldController->GetFloatGameSetting(GMST_fAIMagicSpellMult);
    float fTargetMult = g_pWorldController->GetFloatGameSetting(GMST_fAIRangeMagicSpellMult);
    for (std::list<CombatSpell>::iterator it = m_kSpells.begin(); it != m_kSpells.end(); ++it) {
        Spell* pSpell = (*it).m_pSpell;
        SpellData* pData = pSpell->GetData();
        if (pData && (pData->m_cCastType == SPELL_CAST_SPELL || pData->m_cCastType == SPELL_CAST_POWER)
            && HasEffectWithFlag(pSpell, EFFECT_FLAG_HARMFUL) && !HasEffectWithFlag(pSpell, EFFECT_FLAG_UNREFLECTABLE)
            && !pTarget->IsAffectedBySpell(pSpell)) {
            float fChance = pSpell->CalculateCastChance(GetActor(this), true, 0);
            float fCost = (float)pSpell->m_usMagickaCost;
            float fRating = fCost * fChance;
            if (pData->m_cCastType != SPELL_CAST_POWER && fCost <= fMagicka) {
                float fMult = IsCastOnTarget(pSpell) ? (pTarget->GetMovementBit(11) ? 0.0f : fTargetMult) : fTouchMult;
                fRating = fMult * fRating;
                if (fRating >= fBest) {
                    fBest = fRating;
                    m_pBestSpell = pSpell;
                }
            }
        }
    }
    return fBest;
}

// The flee rating and the health lost, each by its setting, plus something for
// being close. Weak NPCs have a fixed rating against a werewolf.
float CombatSession::RateFleeing() {   // 0x00538d60
    MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
    if (!pTarget || m_pActor->m_sUnknown24) return 0.0f;
    float fRating = (float)m_pActor->m_iFlee;
    if (fRating >= 100.0f) return fRating;
    float fHealthMult = g_pWorldController->GetFloatGameSetting(GMST_fAIFleeHealthMult);
    float fFleeMult = g_pWorldController->GetFloatGameSetting(GMST_fAIFleeFleeMult);
    fRating = fFleeMult * fRating + (1.0f - m_pActor->m_kHealth.GetNormalized()) * fHealthMult;
    int iLevel = m_pActor->GetActorBase()->GetLevel();
    fRating = (m_pActor->m_cActorType == 1 && pTarget->GetFlagWerewolf()
               && iLevel < g_pWorldController->GetGameSettingValue(GMST_iWereWolfLevelToAttack))
        ? (float)g_pWorldController->GetGameSettingValue(GMST_iWereWolfFleeMod) : fRating;
    if (fRating != 0.0f) {
        NiPoint3 kPosition = *m_pActor->GetReferencePosition();
        NiPoint3 kTarget = *pTarget->GetReferencePosition();
        float fBase = (float)g_pWorldController->GetGameSettingValue(GMST_iFightDistanceBase);
        float fDistance = GetDistance(&kTarget, &kPosition);
        fRating = fBase - g_pWorldController->GetFloatGameSetting(GMST_fFightDistanceMultiplier) * fDistance + fRating;
    }
    return fRating;
}
