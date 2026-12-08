// CombatSession: the best potion with an effect.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/alchemy.h>

float CombatSession::ChooseAlchemyWithEffect(short sEffectID) {
    IteratedList* pStacks = m_pActor->GetItemStacks();
    IteratedList::Node* pCursor = pStacks->m_pCursor;
    for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack && pStack->m_pObject->m_kObjectType.Get() == 'HCLA') {
            m_cHasPotions = 1;
            Alchemy* pAlchemy = (Alchemy*)pStack->m_pObject;
            for (unsigned short i = 0; i < 8; ++i) {
                if (pAlchemy->m_akEffects[i].m_sEffectID == sEffectID) {
                    if (!m_pActor->IsAffectedByAlchemy(pAlchemy)) {
                        float fWeight = pAlchemy->m_usValue;
                        if (fWeight > m_fBestPotionWeight) {
                            m_fBestPotionWeight = fWeight;
                            m_pBestPotion = pStack;
                        }
                    }
                    break;
                }
            }
        }
    }
    pStacks->m_pCursor = pCursor;
    if (m_cHasPotions == -1) m_cHasPotions = 0;
    return m_fBestPotionWeight;
}
