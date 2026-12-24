// WeatherController: the colours of the sky, the sun, the fog and the ambient
// light at each time of day.
#include <game/weather_controller.h>

// The original repeats this blend in every function; as a function, inlined or
// not, it compiles to different code.
#define BLEND_WEATHERS(kColor, kField)                                            \
    if (m_fTransitionScalar == 0.0f) {                                            \
        kColor = m_pCurrentWeather->kField;                                       \
    } else {                                                                      \
        kColor.r = (1.0f - m_fTransitionScalar) * m_pCurrentWeather->kField.r;    \
        kColor.r += GetTransitionScalar() * m_pNextWeather->kField.r;             \
        kColor.g = (1.0f - m_fTransitionScalar) * m_pCurrentWeather->kField.g;    \
        kColor.g += GetTransitionScalar() * m_pNextWeather->kField.g;             \
        kColor.b = (1.0f - m_fTransitionScalar) * m_pCurrentWeather->kField.b;    \
        kColor.b += GetTransitionScalar() * m_pNextWeather->kField.b;             \
    }

#define ADD_LIGHTNING_TO(fChannel)               \
    fChannel += m_fActiveThunderFlashIntensity;  \
    if (fChannel > 1.0f) fChannel = 1.0f;

#define ADD_LIGHTNING(kColor)                      \
    if (m_fActiveThunderFlashIntensity != 0.0f) {  \
        ADD_LIGHTNING_TO(kColor.r)                 \
        ADD_LIGHTNING_TO(kColor.g)                 \
        ADD_LIGHTNING_TO(kColor.b)                 \
    }

#define TINT_UNDERWATER(kColor)                                                                                 \
    if (m_bUnderwaterPitchbendState) {                                                                          \
        kColor = m_kUnderwaterColor * m_fUnderwaterColorWeight + kColor * (1.0f - m_fUnderwaterColorWeight);    \
    }

#define WEATHER_COLOR(GetColor, kField)              \
    WeatherColor WeatherController::GetColor() {     \
        WeatherColor kColor;                         \
        BLEND_WEATHERS(kColor, kField)               \
        TINT_UNDERWATER(kColor)                      \
        return kColor;                               \
    }

#define WEATHER_COLOR_WITH_LIGHTNING(GetColor, kField)    \
    WeatherColor WeatherController::GetColor() {          \
        WeatherColor kColor;                              \
        BLEND_WEATHERS(kColor, kField)                    \
        ADD_LIGHTNING(kColor)                             \
        TINT_UNDERWATER(kColor)                           \
        return kColor;                                    \
    }

WEATHER_COLOR(GetAmbientSunriseColor, m_kAmbientSunrise)   // 0x00442610
WEATHER_COLOR(GetAmbientDayColor, m_kAmbientDay)   // 0x00442750
WEATHER_COLOR(GetAmbientSunsetColor, m_kAmbientSunset)   // 0x00442890
WEATHER_COLOR(GetAmbientNightColor, m_kAmbientNight)   // 0x004429d0

WEATHER_COLOR_WITH_LIGHTNING(GetSunSunriseColor, m_kSunSunrise)   // 0x00442b40
WEATHER_COLOR_WITH_LIGHTNING(GetSunDayColor, m_kSunDay)   // 0x00442d10
WEATHER_COLOR_WITH_LIGHTNING(GetSunSunsetColor, m_kSunSunset)   // 0x00442ee0
WEATHER_COLOR_WITH_LIGHTNING(GetSunNightColor, m_kSunNight)   // 0x004430c0

// The disc itself: neither lightning nor water changes it.
WeatherColor WeatherController::GetSunDiscSunsetColor() {   // 0x00443290
    WeatherColor kColor;
    BLEND_WEATHERS(kColor, m_kSunDiscSunset)
    return kColor;
}

WEATHER_COLOR(GetSkySunriseColor, m_kSkySunrise)   // 0x00443350
WEATHER_COLOR(GetSkyDayColor, m_kSkyDay)   // 0x00443490
WEATHER_COLOR(GetSkySunsetColor, m_kSkySunset)   // 0x004435f0
WEATHER_COLOR(GetSkyNightColor, m_kSkyNight)   // 0x00443750

WEATHER_COLOR_WITH_LIGHTNING(GetFogSunriseColor, m_kFogSunrise)   // 0x004438b0
WEATHER_COLOR_WITH_LIGHTNING(GetFogDayColor, m_kFogDay)   // 0x00443a70
WEATHER_COLOR_WITH_LIGHTNING(GetFogSunsetColor, m_kFogSunset)   // 0x00443c30
WEATHER_COLOR_WITH_LIGHTNING(GetFogNightColor, m_kFogNight)   // 0x00443df0

WeatherColor WeatherController::ApplyUnderwaterColor(WeatherColor kColor) {   // 0x004532a0
    return m_kUnderwaterColor * m_fUnderwaterColorWeight + kColor * (1.0f - m_fUnderwaterColorWeight);
}
