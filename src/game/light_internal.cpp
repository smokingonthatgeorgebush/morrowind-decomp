// Light: the light an actor carries while it holds one.
#include <game/light.h>
#include <game/mobile.h>
#include <ni/NiColor.h>
#include <ni/NiPointLight.h>

static inline NiColor operator-(const NiColor& kColor) {
    NiColor kResult;
    kResult.r = -kColor.r;
    kResult.g = -kColor.g;
    kResult.b = -kColor.b;
    return kResult;
}

// NOT MATCHING YET (0x004d3580): 228 bytes against 220. The colour reads
// match (red and green as bytes, blue from the whole word), but the original
// keeps red on the FPU stack until the call and negates it there, copying only
// green and blue through the negated temporary; ours stores red with them.
// Tried: plain component negation, a MakeColor temporary, unary minus, red
// computed last, the colour built in one expression, bitfields, a packed word.
void Light::SetupInternalLight(MobileActor* pMobile) {
    NiColor kColor;
    kColor.r = m_aucColor[0] * (1.0f / 255.0f);
    kColor.g = m_aucColor[1] * (1.0f / 255.0f);
    kColor.b = (int)((m_uiColor >> 16) & 0xFF) * (1.0f / 255.0f);
    if (m_uiFlags & 4) {
        kColor = -kColor;
    }
    pMobile->SetLightEffectColor(kColor);
    LightData* pData = pMobile->m_pLightMagicEffectData;
    if (pData) {
        NiPointLight* pLight = pData->m_spLight.m_pObject;
        if ((unsigned int)m_iRadius > pData->m_uiRadius) pMobile->SetLightEffectFalloff(m_iRadius);
        pLight->m_fDimmer = 1.0f;
        pLight->m_uiRevisionID++;
    }
}
