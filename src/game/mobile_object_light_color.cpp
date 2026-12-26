// MobileObject: adding a colour to the light that light effects put on it.
#include <game/light_color.h>
#include <game/mobile.h>
#include <ni/NiPointLight.h>

// Adds to the colour of the light there is, or gives it this one.
void MobileObject::SetLightEffectColor(LightColor kColor) {   // 0x005623c0
    LightColor kLight = m_pLightMagicEffectData ? (LightColor&)m_pLightMagicEffectData->m_spLight->m_kDiffuse : LightColor(0.0f, 0.0f, 0.0f);
    SetLightEffectDiffuseCol(kLight.IsLit() ? (LightColor&)(kColor + kLight) : kColor);
}

LightColor MobileObject::GetLightEffectDiffuseCol() {   // 0x0051a8a0
    return m_pLightMagicEffectData ? *(LightColor*)&m_pLightMagicEffectData->m_spLight->m_kDiffuse : LightColor(0.0f, 0.0f, 0.0f);
}
