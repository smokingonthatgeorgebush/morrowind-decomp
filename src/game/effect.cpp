// TES3::Effect: one effect of a spell, enchantment or potion.
#include <game/data_handler.h>
#include <game/game_setting.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/world_controller.h>

float Effect::CalculateCost(const Effect* pEffect) {
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    MagicEffect* pMagicEffect = pData->GetMagicEffect(pEffect->m_sEffectID);
    float fDuration = (float)pEffect->m_iDuration;
    if (!(g_auiEffectFlags[pEffect->m_sEffectID] & EFFECT_FLAG_APPLIED_ONCE)) {
        fDuration = (float)(pEffect->m_iDuration > 1 ? pEffect->m_iDuration : 1);
    }
    float fMagnitude = ((float)pEffect->m_iMagnitudeMax + pEffect->m_iMagnitudeMin) * 0.5f;
    float fCost = fMagnitude * (pMagicEffect->m_fBaseMagickaCost * 0.1f) * fDuration + (pMagicEffect->m_fBaseMagickaCost * 0.05f) * pEffect->m_iRadius;
    if (pEffect->m_cRangeType == 2) fCost *= 1.5f;
    return fCost * g_pDataHandler->GetGameSetting(GMST_fEffectCostMult)->m_fValue;
}
