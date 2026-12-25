// CombatSession: weighing the spells and potions that have a use.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/alchemy.h>
#include <game/magic.h>

static inline MobileActor* GetActor(CombatSession* pSession) { return pSession->m_pActor; }

// Spells and powers only.
static inline bool CanCast(SpellData* pData) {
    return pData && (pData->m_cCastType == SPELL_CAST_SPELL || pData->m_cCastType == SPELL_CAST_POWER);
}

// NOT MATCHING YET (0x00537d40): one byte long. The original keeps the iterator
// in ebx and the effect id in bp, ours the other way round. Tried: iterator and
// pointer locals, inline helpers for the tests, other cost expressions; and,
// with the data block, seven ways to look for the effect and six loops.
// Also with the list holding CombatSpell: copies, references and loop forms.
float CombatSession::WeighSpellsWithEffect(short sEffectID) {
    if (!m_kSpells.size()) return 0.0f;
    float fMagicka = m_pActor->m_kMagicka.GetCurrent();
    if (fMagicka == 0.0f) return 0.0f;
    for (std::list<CombatSpell>::iterator it = m_kSpells.begin(); it != m_kSpells.end(); ++it) {
        Spell* pSpell = (*it).m_pSpell;
        SpellData* pData = pSpell->GetData();
        if (CanCast(pData)) {
            m_cHasSpells = 1;
            for (unsigned short i = 0; i < 8; ++i) {
                if (pData->m_akEffects[i].m_sEffectID == sEffectID) {
                    if (!m_pActor->IsAffectedBySpell(pSpell)) {
                        float fChance = pSpell->CalculateCastChance(GetActor(this), true, 0);
                        float fCost = pSpell->m_usMagickaCost;
                        float fWeight = fCost * fChance;
                        if (fCost <= fMagicka && fWeight >= m_fBestSpellWeight) {
                            m_fBestSpellWeight = fWeight;
                            m_pBestSpell = pSpell;
                        }
                    }
                    break;
                }
            }
        }
    }
    if (m_cHasSpells == -1) m_cHasSpells = 0;
    return m_fBestSpellWeight;
}

// A cure counters the effect with at least the same magnitude.
float CombatSession::WeighSpellsCuring(ActiveMagicEffect kEffect) {   // 0x00537e50
    if (!m_kSpells.size()) return 0.0f;
    float fMagicka = m_pActor->m_kMagicka.GetCurrent();
    if (fMagicka == 0.0f) return 0.0f;
    for (std::list<CombatSpell>::iterator it = m_kSpells.begin(); it != m_kSpells.end(); ++it) {
        Spell* pSpell = (*it).m_pSpell;
        SpellData* pData = pSpell->GetData();
        if (pData && (pData->m_cCastType == SPELL_CAST_SPELL || pData->m_cCastType == SPELL_CAST_POWER)) {
            for (int i = 0; i < 8; ++i) {
                Effect& kCure = pData->m_akEffects[i];
                if (kCure.m_sEffectID != -1) {
                    for (int j = 0; j < 5; ++j) {
                        int iCounter = g_aiCounterEffects[kEffect.m_sMagicEffectID][j];
                        if (iCounter != 143 && kCure.m_sEffectID == iCounter
                            && (!kEffect.m_usUnresistedMagnitude || kCure.m_iMagnitudeMax >= kEffect.m_usUnresistedMagnitude)
                            && !m_pActor->IsAffectedBySpell(pSpell)) {
                            float fChance = pSpell->CalculateCastChance(GetActor(this), true, 0);
                            float fCost = pSpell->m_usMagickaCost;
                            float fWeight = fCost * fChance;
                            if (fCost <= fMagicka && fWeight >= m_fBestSpellWeight) {
                                m_fBestSpellWeight = fWeight;
                                m_pBestSpell = pSpell;
                            }
                        }
                    }
                }
            }
        }
    }
    return m_fBestSpellWeight;
}

// The same for potions; the dearest wins.
float CombatSession::WeighAlchemyCuring(ActiveMagicEffect kEffect) {   // 0x00538400
    IteratedList* pStacks = m_pActor->GetItemStacks();
    IteratedList::Node* pCursor = pStacks->m_pCursor;
    for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack && pStack->m_pObject->m_kObjectType.Get() == 'HCLA') {
            AlchemyStats* pStats = ((Alchemy*)pStack->m_pObject)->GetStats();
            for (int i = 0; i < 8; ++i) {
                if (pStats->m_akEffects[i].m_sEffectID != -1) {
                    for (int j = 0; j < 5; ++j) {
                        int iCounter = g_aiCounterEffects[kEffect.m_sMagicEffectID][j];
                        if (iCounter != 143 && pStats->m_akEffects[i].m_sEffectID == iCounter
                            && (!kEffect.m_usUnresistedMagnitude
                                || pStats->m_akEffects[i].m_iMagnitudeMax >= kEffect.m_usUnresistedMagnitude)
                            && !m_pActor->IsAffectedByAlchemy((Alchemy*)pStack->m_pObject)) {
                            float fWeight = pStats->m_usValue;
                            if (fWeight > m_fBestPotionWeight) {
                                m_fBestPotionWeight = fWeight;
                                m_pBestPotion = pStack;
                            }
                        }
                    }
                }
            }
        }
    }
    pStacks->m_pCursor = pCursor;
    return m_fBestPotionWeight;
}
