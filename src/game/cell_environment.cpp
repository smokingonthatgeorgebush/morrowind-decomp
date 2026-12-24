// An interior cell's colours, fog and water.
#include <windows.h>
#include <game/cell.h>
#include <game/global_variable.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>

#define COLOR_SCALE (1.0f / 255.0f)

// Copies the result as a WeatherColor, the type the original must have used
// here: assigned as an NiColor it goes through other registers.
#define TINT_UNDERWATER(pColor) \
    *(WeatherColor*)pColor = g_pWorldController->m_pWeatherController->ApplyUnderwaterColor(*pColor)

void Cell::GetAmbientColor(NiColor* pColor) {
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) {
        pColor->r = GetRValue(m_uiAmbientColor) * COLOR_SCALE;
        pColor->g = GetGValue(m_uiAmbientColor) * COLOR_SCALE;
        pColor->b = GetBValue(m_uiAmbientColor) * COLOR_SCALE;
    } else {
        pColor->r = 0.0f;
        pColor->g = 0.0f;
        pColor->b = 0.0f;
    }
    if (g_pWorldController->m_pWeatherController->m_bUnderwaterPitchbendState) {
        TINT_UNDERWATER(pColor);
    }
}

void Cell::GetSunColor(NiColor* pColor) {
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) {
        pColor->r = GetRValue(m_uiSunColor) * COLOR_SCALE;
        pColor->g = GetGValue(m_uiSunColor) * COLOR_SCALE;
        pColor->b = GetBValue(m_uiSunColor) * COLOR_SCALE;
    } else {
        pColor->r = 1.0f;
        pColor->g = 1.0f;
        pColor->b = 1.0f;
    }
    if (g_pWorldController->m_pWeatherController->m_bUnderwaterPitchbendState) {
        TINT_UNDERWATER(pColor);
    }
}

void Cell::GetFogColor(NiColor* pColor) {
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) {
        pColor->r = GetRValue(m_uiFogColor) * COLOR_SCALE;
        pColor->g = GetGValue(m_uiFogColor) * COLOR_SCALE;
        pColor->b = GetBValue(m_uiFogColor) * COLOR_SCALE;
    } else {
        pColor->r = 0.0f;
        pColor->g = 0.0f;
        pColor->b = 0.0f;
    }
    if (g_pWorldController->m_pWeatherController->m_bUnderwaterPitchbendState) {
        TINT_UNDERWATER(pColor);
    }
}

float Cell::GetFogDensity() {
    if (g_pWorldController->m_pWeatherController->m_bUnderwaterPitchbendState) {
        unsigned char ucFlags = (unsigned char)m_uiCellFlags;
        if ((ucFlags & 1) && !(ucFlags & 0x80)) {
            return g_pWorldController->m_pWeatherController->GetUnderwaterFogDensity(g_pWorldController->m_pGvarGameHour->GetFloatValue())
                * m_fFogDensity;
        }
        return g_pWorldController->m_pWeatherController->GetUnderwaterFogDensity(g_pWorldController->m_pGvarGameHour->GetFloatValue());
    }
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) return m_fFogDensity;
    return 1.0f;
}

float Cell::GetWaterLevel() {
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) return m_fWaterLevel;
    return 0.0f;
}

unsigned int* Cell::GetExteriorFogOfWarBits() {
    if (m_pFogOfWar) return m_pFogOfWar->m_auiBits;
    return 0;
}
