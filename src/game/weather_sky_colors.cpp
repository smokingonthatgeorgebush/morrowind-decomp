// WeatherController::SetSkyColors: the sky dome's vertices come in pairs, one
// of each colour.
#include <game/sky_shape.h>
#include <game/util.h>
#include <game/weather_controller.h>

static inline unsigned int PackColor(const NiColor& kColor) {
    return (((((FloatToInt(255.0f) << 8) | FloatToInt(kColor.r * 255.0f)) << 8) |
             FloatToInt(kColor.g * 255.0f)) << 8) | FloatToInt(kColor.b * 255.0f);
}

void WeatherController::SetSkyColors(NiColor kColor0, NiColor kColor1) {   // 0x0043ba40
    SkyVertexColor* pColors = ((SkyShape*)m_apTriShapes[0])->m_pData->m_pColors;
    unsigned int uiColor0 = PackColor(kColor0);
    unsigned int uiColor1 = PackColor(kColor1);
    for (int i = 0; i < 16; ++i) {
        pColors[0].m_uiColor = uiColor0;
        pColors[1].m_uiColor = uiColor1;
        pColors += 2;
    }
    ((SkyShape*)m_apTriShapes[0])->Slot3C();
    ((SkyShape*)m_apTriShapes[0])->m_pData->MarkAsChanged();
}
