// CombatSession: considering spells and potions.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/magic.h>
#include <game/reference.h>
#include <game/util.h>

// Only fully drained statistics pass the second test, and the effect id is
// never filled in, so nothing comes of the result.
ActiveMagicEffect* CombatSession::FindDrainedStatistic(ActiveMagicEffect* pResult) {
    float fBest = 0.0f;
    ActiveMagicEffect kResult;
    kResult.Reset();
    int i;
    for (i = 0; i < 8; ++i) {
        Statistic* pStatistic = &m_pActor->m_akAttributes[i];
        if (pStatistic) {
            float fValue = pStatistic->GetNormalized();
            if (fValue < 0.5f && fValue <= fBest) {
                fBest = fValue;
                kResult.m_cSkillOrAttributeID = i;
            }
        }
    }
    // The skills carry on from where the attributes stopped, skipping the
    // first eight.
    for (; i < 27; ++i) {
        Statistic* pStatistic = m_pActor->GetSkillStatistic(i);
        if (pStatistic) {
            float fValue = pStatistic->GetNormalized();
            if (fValue < 0.5f && fValue <= fBest) {
                fBest = fValue;
                kResult.m_cSkillOrAttributeID = i;
            }
        }
    }
    *pResult = kResult;
    return pResult;
}

void CombatSession::ConsiderSummonSpells() {
    if (m_pActor->m_kActiveMagicEffects.m_uiCount) {
        ActiveMagicEffectNode* pHead = m_pActor->m_kActiveMagicEffects.m_pHead;
        for (ActiveMagicEffectNode* p = pHead->m_pNext; p != pHead; p = p->m_pNext)
            if (p->m_kData.m_bIsIllegalSummon) return;
    }
    WeighSpellsWithEffect(0x66);
    WeighSpellsWithEffect(0x67);
    WeighSpellsWithEffect(0x68);
    WeighSpellsWithEffect(0x69);
    WeighSpellsWithEffect(0x6A);
    WeighSpellsWithEffect(0x6B);
    WeighSpellsWithEffect(0x6C);
    WeighSpellsWithEffect(0x6D);
    WeighSpellsWithEffect(0x6E);
    WeighSpellsWithEffect(0x6F);
    WeighSpellsWithEffect(0x70);
    WeighSpellsWithEffect(0x71);
    WeighSpellsWithEffect(0x72);
    WeighSpellsWithEffect(0x73);
    WeighSpellsWithEffect(0x74);
}

void CombatSession::ConsiderFatigueSpells() {
    if (m_pActor->m_kFatigue.GetNormalized() < 0.5f) {
        WeighSpellsWithEffect(0x58);
        WeighSpellsWithEffect(0x52);
        WeighSpellsWithEffect(0x4D);
    }
}

void CombatSession::ConsiderRestoreSpells() {
    ActiveMagicEffect kEffect;
    FindDrainedStatistic(&kEffect);
    if (kEffect.m_sMagicEffectID != -1) WeighSpellsCuring(kEffect);
}

void CombatSession::ConsiderCureSpells() {
    if (m_pActor->m_kActiveMagicEffects.m_uiCount) {
        ActiveMagicEffectNode* p = m_pActor->m_kActiveMagicEffects.m_pHead->m_pNext;
        ActiveMagicEffect kEffect;
        kEffect.Reset();
        for (; p != m_pActor->m_kActiveMagicEffects.m_pHead; p = p->m_pNext) {
            kEffect.CopyFrom(p->m_kData);
            if (kEffect.m_bIsHarmful) {
                // A weak effect is only sometimes worth curing.
                if ((short)kEffect.m_usDuration * kEffect.m_usUnresistedMagnitude > 25 || TES3_Rand(0) % 100 < 25)
                    WeighSpellsCuring(kEffect);
            }
        }
    }
}

void CombatSession::ConsiderTargetSpells() {
    MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
    if (!pTarget) return;
    switch (m_iSelectedAction) {
    case COMBAT_ACTION_FLEE:
        WeighSpellsWithEffect(0x27);
    case COMBAT_ACTION_MARKSMAN:
    case COMBAT_ACTION_CAST_ON_TARGET:
        WeighSpellsWithEffect(0x28);
        break;
    case COMBAT_ACTION_MELEE:
    case COMBAT_ACTION_HAND_TO_HAND:
    case COMBAT_ACTION_CAST_ON_TOUCH:
        if (!((Actor*)m_pActor->m_pReference->m_pBaseObject)->CanFly() &&
            (pTarget->GetReferencePosition()->z > m_pActor->GetReferencePosition()->z + 128.0f ||
             pTarget->GetMovementBit(13)))
            WeighSpellsWithEffect(0x0A);
        WeighSpellsWithEffect(0x2A);
        WeighSpellsWithEffect(0x03);
        break;
    }
    if (pTarget->GetActorBit(14)) {
        WeighSpellsWithEffect(0x2E);
        WeighSpellsWithEffect(0x44);
        WeighSpellsWithEffect(0x5D);
    }
}

void CombatSession::ConsiderSummonPotions() {
    if (m_pActor->m_kActiveMagicEffects.m_uiCount) {
        ActiveMagicEffectNode* pHead = m_pActor->m_kActiveMagicEffects.m_pHead;
        for (ActiveMagicEffectNode* p = pHead->m_pNext; p != pHead; p = p->m_pNext)
            if (p->m_kData.m_bIsIllegalSummon) return;
    }
    ChooseAlchemyWithEffect(0x66);
    ChooseAlchemyWithEffect(0x67);
    ChooseAlchemyWithEffect(0x68);
    ChooseAlchemyWithEffect(0x69);
    ChooseAlchemyWithEffect(0x6A);
    ChooseAlchemyWithEffect(0x6B);
    ChooseAlchemyWithEffect(0x6C);
    ChooseAlchemyWithEffect(0x6D);
    ChooseAlchemyWithEffect(0x6E);
    ChooseAlchemyWithEffect(0x6F);
    ChooseAlchemyWithEffect(0x70);
    ChooseAlchemyWithEffect(0x71);
    ChooseAlchemyWithEffect(0x72);
    ChooseAlchemyWithEffect(0x73);
    ChooseAlchemyWithEffect(0x74);
}

void CombatSession::ConsiderCombatPotions() {
    ChooseAlchemyWithEffect(0x78);
    ChooseAlchemyWithEffect(0x79);
    ChooseAlchemyWithEffect(0x7A);
    ChooseAlchemyWithEffect(0x7B);
    ChooseAlchemyWithEffect(0x7C);
    ChooseAlchemyWithEffect(0x7D);
    ChooseAlchemyWithEffect(0x7F);
    ChooseAlchemyWithEffect(0x80);
    ChooseAlchemyWithEffect(0x81);
    ChooseAlchemyWithEffect(0x82);
    ChooseAlchemyWithEffect(0x83);
}

void CombatSession::ConsiderFatiguePotions() {
    if (m_pActor->m_kFatigue.GetNormalized() < 0.5f) {
        ChooseAlchemyWithEffect(0x58);
        ChooseAlchemyWithEffect(0x52);
        ChooseAlchemyWithEffect(0x4D);
    }
}

void CombatSession::ConsiderRestorePotions() {
    ActiveMagicEffect kEffect;
    FindDrainedStatistic(&kEffect);
    if (kEffect.m_sMagicEffectID != -1) WeighAlchemyCuring(kEffect);
}

void CombatSession::ConsiderCurePotions() {
    if (m_pActor->m_kActiveMagicEffects.m_uiCount) {
        ActiveMagicEffectNode* p = m_pActor->m_kActiveMagicEffects.m_pHead->m_pNext;
        ActiveMagicEffect kEffect;
        kEffect.Reset();
        for (; p != m_pActor->m_kActiveMagicEffects.m_pHead; p = p->m_pNext) {
            kEffect.CopyFrom(p->m_kData);
            if (kEffect.m_bIsHarmful) {
                if ((short)kEffect.m_usDuration * kEffect.m_usUnresistedMagnitude > 25 || TES3_Rand(0) % 100 < 25)
                    WeighAlchemyCuring(kEffect);
            }
        }
    }
}

void CombatSession::ConsiderTargetPotions() {
    MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
    if (!pTarget) return;
    switch (m_iSelectedAction) {
    case COMBAT_ACTION_FLEE:
        ChooseAlchemyWithEffect(0x27);
    case COMBAT_ACTION_MARKSMAN:
    case COMBAT_ACTION_CAST_ON_TARGET:
        ChooseAlchemyWithEffect(0x28);
        break;
    case COMBAT_ACTION_MELEE:
    case COMBAT_ACTION_HAND_TO_HAND:
    case COMBAT_ACTION_CAST_ON_TOUCH:
        // Unlike the spells, a flying target is enough on its own.
        if ((!((Actor*)m_pActor->m_pReference->m_pBaseObject)->CanFly() &&
             pTarget->GetReferencePosition()->z > m_pActor->GetReferencePosition()->z + 128.0f) ||
            pTarget->GetMovementBit(13))
            ChooseAlchemyWithEffect(0x0A);
        ChooseAlchemyWithEffect(0x2A);
        ChooseAlchemyWithEffect(0x03);
        break;
    }
    if (pTarget->GetActorBit(14)) {
        ChooseAlchemyWithEffect(0x2E);
        ChooseAlchemyWithEffect(0x44);
        ChooseAlchemyWithEffect(0x5D);
    }
}
