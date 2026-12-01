// TES3::Spell: the school of the effect the caster is worst at.
#include <game/data_handler.h>
#include <game/magic.h>

int Spell::GetLeastProficientSchool(MobileActor* pMobile) {
    Effect* pEffect = GetLeastProficientEffect(pMobile);
    if (pEffect && pEffect->m_sEffectID != -1) {
        NonDynamicData* pNonDynamicData = g_pDataHandler->m_pNonDynamicData;
        MagicEffect* pMagicEffect = pNonDynamicData->GetMagicEffect(pEffect->m_sEffectID);
        if (pMagicEffect) return pMagicEffect->m_iSchool;
    }
    return -1;
}
