// TES3::WeatherController: the fog colour as the renderer's background,
// showing and hiding the sky, and the current weather.
#include <game/data_handler.h>
#include <game/util.h>
#include <game/ui.h>
#include <game/water_controller.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>
#include <ni/NiFogProperty.h>
#include <ni/NiNode.h>
#include <ni/NiRenderer.h>

void WeatherController::SetBackgroundToFog(NiPointer<NiRenderer> spRenderer) {
    spRenderer->SetBackgroundColor(m_kCurrentFogColor);
}

// Packs the current fog colour (opaque) into the property.
// NOT MATCHING YET (0x0043eb80): the original builds the packed colour in
// eax and loads the property's vtable into edx when releasing the pointer;
// ours swaps the two registers. Tried: (m_kCurrentFogColor.r) in parentheses,
// which fixes the registers but loads that component on the FPU; colour copies
// by constructor, by value and by reference, and an inline packing function.
void WeatherController::SetFogColour(NiPointer<NiFogProperty> spFog) {
    float fB = m_kCurrentFogColor.b;
    float fG = m_kCurrentFogColor.g;
    float fR = m_kCurrentFogColor.r;
    int iA = FloatToInt(255.0f);
    int iR = FloatToInt(fR * 255.0f);
    int iG = FloatToInt(fG * 255.0f);
    int iB = FloatToInt(fB * 255.0f);
    spFog->m_uiColor = (((iA << 8 | iR) << 8 | iG) << 8) | iB;
}

void WeatherController::EnableSky() {
    g_pWorldController->m_pMenuController->m_uiGameplayFlags &= ~GAMEPLAY_FLAG_SKY_DISABLED;
    m_spSkyRoot->SetAppCulled(false);
    m_spRainRoot->SetAppCulled(false);
    m_spSnowRoot->SetAppCulled(false);
    m_spStormRoot->SetAppCulled(false);
    m_pSunGlare->SetAppCulled(false);
    m_fSmoothedSunglareVis = 1.0f;
}

// Also hides the water's sky reflection.
void WeatherController::DisableSky() {
    g_pWorldController->m_pMenuController->m_uiGameplayFlags |= GAMEPLAY_FLAG_SKY_DISABLED;
    m_spSkyRoot->SetAppCulled(true);
    m_spRainRoot->SetAppCulled(true);
    m_spSnowRoot->SetAppCulled(true);
    if (g_pDataHandler && g_pDataHandler->m_pWaterController) g_pDataHandler->m_pWaterController->SetRipplesShown(0);
    m_spStormRoot->SetAppCulled(true);
    m_pSunGlare->SetAppCulled(true);
    m_fSmoothedSunglareVis = 0.0f;
}

int WeatherController::GetCurrentWeatherIndex() {
    if (m_pCurrentWeather) return m_pCurrentWeather->m_iIndex;
    return -1;
}
