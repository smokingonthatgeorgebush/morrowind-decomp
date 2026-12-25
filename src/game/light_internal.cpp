// Light: the light an actor carries while it holds one.
#include <game/light.h>
#include <game/light_color.h>
#include <game/mobile.h>
#include <ni/NiPointLight.h>

#define LIGHT_FLAG_NEGATIVE 4   // takes light away

// A record's colour, 0x00BBGGRR, as three floats from 0 to 1.
#define COLOR_GREEN(uiColor) ((unsigned char)((unsigned short)(uiColor) >> 8))
#define COLOR_BLUE(uiColor) ((int)(((uiColor) >> 16) & 0xFF))

void Light::SetupInternalLight(MobileActor* pMobile) {   // 0x004d3580
    LightColor kColor(m_aucColor[0] * (1.0f / 255.0f), COLOR_GREEN(m_uiColor) * (1.0f / 255.0f), COLOR_BLUE(m_uiColor) * (1.0f / 255.0f));
    if (m_uiFlags & LIGHT_FLAG_NEGATIVE) kColor = -kColor;
    pMobile->SetLightEffectColor(kColor);
    LightData* pData = pMobile->m_pLightMagicEffectData;
    if (pData) {
        NiPointLight* pLight = pData->m_spLight;
        if ((unsigned int)m_iRadius > pData->m_uiRadius) pMobile->SetLightEffectFalloff(m_iRadius);
        pLight->m_fDimmer = 1.0f;
        pLight->m_uiRevisionID++;
    }
}
