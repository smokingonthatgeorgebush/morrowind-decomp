// CombatSession: weighing the spells and potions that have a use.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/alchemy.h>
#include <game/magic.h>

// NOT MATCHING YET (0x00537d40): one byte long. The original keeps this in esi
// and the iterator in ebx; ours uses edi and ebp. Tried: iterator and pointer
// locals, inline helpers for the cast type test, other cost expressions.
float CombatSession::WeighSpellsWithEffect(short sEffectID) {
    if (!m_kSpells.size()) return 0.0f;
    float fMagicka = m_pActor->m_kMagicka.GetCurrent();
    if (fMagicka == 0.0f) return 0.0f;
    for (std::list<Spell*>::iterator it = m_kSpells.begin(); it != m_kSpells.end(); ++it) {
        Spell* pSpell = *it;
        // Spells and powers only.
        if (&pSpell->m_cCastType && (pSpell->m_cCastType == 0 || pSpell->m_cCastType == 5)) {
            m_cHasSpells = 1;
            for (unsigned short i = 0; i < 8; ++i) {
                if (pSpell->m_akEffects[i].m_sEffectID == sEffectID) {
                    if (!m_pActor->IsAffectedBySpell(pSpell)) {
                        float fChance = pSpell->CalculateCastChance(m_pActor, true, 0);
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

// NOT MATCHING YET (0x00537e50): one byte short, same register choice as above.
float CombatSession::WeighSpellsCuring(ActiveMagicEffect kEffect) {
    if (!m_kSpells.size()) return 0.0f;
    float fMagicka = m_pActor->m_kMagicka.GetCurrent();
    if (fMagicka == 0.0f) return 0.0f;
    for (std::list<Spell*>::iterator it = m_kSpells.begin(); it != m_kSpells.end(); ++it) {
        Spell* pSpell = *it;
        if (&pSpell->m_cCastType && (pSpell->m_cCastType == 0 || pSpell->m_cCastType == 5)) {
            for (int i = 0; i < 8; ++i) {
                if (pSpell->m_akEffects[i].m_sEffectID != -1) {
                    for (int j = 0; j < 5; ++j) {
                        int iCounter = g_aiCounterEffects[kEffect.m_sMagicEffectID][j];
                        if (iCounter != 143 && pSpell->m_akEffects[i].m_sEffectID == iCounter &&
                            (!kEffect.m_usUnresistedMagnitude ||
                             pSpell->m_akEffects[i].m_iMagnitudeMax >= kEffect.m_usUnresistedMagnitude) &&
                            !m_pActor->IsAffectedBySpell(pSpell)) {
                            float fChance = pSpell->CalculateCastChance(m_pActor, true, 0);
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

// NOT MATCHING YET (0x00538400): 300 bytes against 309.
float CombatSession::WeighAlchemyCuring(ActiveMagicEffect kEffect) {
    IteratedList* pStacks = m_pActor->GetItemStacks();
    IteratedList::Node* pCursor = pStacks->m_pCursor;
    for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack && pStack->m_pObject->m_kObjectType.Get() == 'HCLA') {
            Alchemy* pAlchemy = (Alchemy*)pStack->m_pObject;
            for (int i = 0; i < 8; ++i) {
                if (pAlchemy->m_akEffects[i].m_sEffectID != -1) {
                    for (int j = 0; j < 5; ++j) {
                        int iCounter = g_aiCounterEffects[kEffect.m_sMagicEffectID][j];
                        if (iCounter != 143 && pAlchemy->m_akEffects[i].m_sEffectID == iCounter &&
                            (!kEffect.m_usUnresistedMagnitude ||
                             pAlchemy->m_akEffects[i].m_iMagnitudeMax >= kEffect.m_usUnresistedMagnitude) &&
                            !m_pActor->IsAffectedByAlchemy(pAlchemy)) {
                            float fWeight = pAlchemy->m_usValue;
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
