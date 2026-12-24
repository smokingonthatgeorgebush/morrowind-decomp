// WeatherController: how far one sees over land and under water, and the tilt of
// falling rain and snow.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/weather_controller.h>

extern const WeatherVector g_kUnitX;   // 0x007de690: NiPoint3's (1, 0, 0)

#define IS_RAIN_OR_SNOW(pWeather) \
    (pWeather == m_apWeathers[4] || pWeather == m_apWeathers[5] || pWeather == m_apWeathers[8])

WeatherVector* WeatherController::GetPrecipitationTiltAxis(WeatherVector* pkResult) {   // 0x00442350
    if (m_pNextWeather && IS_RAIN_OR_SNOW(m_pNextWeather)) {
        if (IS_RAIN_OR_SNOW(m_pCurrentWeather)) {
            WeatherVector kNext = m_pNextWeather->m_kPrecipitationTiltAxis * m_fTransitionScalar;
            WeatherVector kCurrent = m_pCurrentWeather->m_kPrecipitationTiltAxis * (1.0f - m_fTransitionScalar);
            pkResult->x = kCurrent.x + kNext.x;
            pkResult->y = kCurrent.y + kNext.y;
            pkResult->z = kCurrent.z + kNext.z;
            return pkResult;
        }
        *pkResult = m_pNextWeather->m_kPrecipitationTiltAxis;
        return pkResult;
    }
    if (IS_RAIN_OR_SNOW(m_pCurrentWeather)) {
        *pkResult = m_pCurrentWeather->m_kPrecipitationTiltAxis;
        return pkResult;
    }
    *pkResult = g_kUnitX;
    return pkResult;
}

// Changes from night to day and back within m_fFogDepthChangeSpeed hours after
// sunrise and sunset.
float WeatherController::GetFogDepth(float fGameHour) {   // 0x00443fb0
    float fDepth = 0.0f;
    if (m_fTransitionScalar == 0.0f) {
        if (fGameHour > (GetSunriseHour() + GetFogDepthChangeSpeed()) && fGameHour <= GetSunsetHour()) {
            fDepth = m_pCurrentWeather->m_fFogDepthDay;
        } else if (fGameHour > GetSunsetHour() + m_fFogDepthChangeSpeed || fGameHour <= GetSunriseHour()) {
            fDepth = m_pCurrentWeather->m_fFogDepthNight;
        } else if (fGameHour <= (GetSunriseHour() + GetFogDepthChangeSpeed())) {
            float fTime = (fGameHour - GetSunriseHour()) / m_fFogDepthChangeSpeed;
            fDepth = (1.0f - fTime) * m_pCurrentWeather->m_fFogDepthNight + fTime * m_pCurrentWeather->m_fFogDepthDay;
        } else if (fGameHour > GetSunsetHour()) {
            float fTime = (fGameHour - GetSunsetHour()) / m_fFogDepthChangeSpeed;
            fDepth = (1.0f - fTime) * m_pCurrentWeather->m_fFogDepthDay + fTime * m_pCurrentWeather->m_fFogDepthNight;
        }
    } else {
        if (fGameHour > (GetSunriseHour() + GetFogDepthChangeSpeed()) && fGameHour <= GetSunsetHour()) {
            fDepth = (1.0f - m_fTransitionScalar) * m_pCurrentWeather->m_fFogDepthDay + m_pNextWeather->m_fFogDepthDay * m_fTransitionScalar;
        } else if (fGameHour > GetSunsetHour() + m_fFogDepthChangeSpeed || fGameHour <= GetSunriseHour()) {
            fDepth = (1.0f - m_fTransitionScalar) * m_pCurrentWeather->m_fFogDepthNight + m_pNextWeather->m_fFogDepthNight * m_fTransitionScalar;
        } else if (fGameHour <= (GetSunriseHour() + GetFogDepthChangeSpeed())) {
            float fTime = (fGameHour - GetSunriseHour()) / m_fFogDepthChangeSpeed;
            fDepth = ((1.0f - fTime) * m_pCurrentWeather->m_fFogDepthNight + fTime * m_pCurrentWeather->m_fFogDepthDay) * (1.0f - m_fTransitionScalar) +
                     ((1.0f - fTime) * m_pNextWeather->m_fFogDepthNight + fTime * m_pNextWeather->m_fFogDepthDay) * m_fTransitionScalar;
        } else if (fGameHour > GetSunsetHour()) {
            float fTime = (fGameHour - GetSunsetHour()) / m_fFogDepthChangeSpeed;
            fDepth = ((1.0f - fTime) * m_pCurrentWeather->m_fFogDepthDay + fTime * m_pCurrentWeather->m_fFogDepthNight) * (1.0f - m_fTransitionScalar) +
                     ((1.0f - fTime) * m_pNextWeather->m_fFogDepthDay + fTime * m_pNextWeather->m_fFogDepthNight) * m_fTransitionScalar;
        }
    }
    return fDepth;
}

// The five values: sunrise, day, sunset, night and indoors.
float WeatherController::GetUnderwaterFogDensity(float fGameHour) {   // 0x00444250
    float fNoon = (m_fSunriseHour + m_fSunsetHour) * 0.5f;
    if (m_pDataHandler->GetCurrentCell()->IsInterior() && !m_pDataHandler->GetCurrentCell()->BehavesAsExterior()) {
        return m_afUnderwaterFog[4];
    }
    if (fGameHour < m_fSunriseHour) {
        float fTime = fGameHour / m_fSunriseHour;
        return (1.0f - fTime) * m_afUnderwaterFog[3] + fTime * m_afUnderwaterFog[0];
    }
    if (fGameHour < fNoon) {
        float fTime = (fGameHour - m_fSunriseHour) / (fNoon - m_fSunriseHour);
        return (1.0f - fTime) * m_afUnderwaterFog[0] + fTime * m_afUnderwaterFog[1];
    }
    if (fGameHour < m_fSunsetHour) {
        float fTime = (fGameHour - fNoon) / (m_fSunsetHour - fNoon);
        return (1.0f - fTime) * m_afUnderwaterFog[1] + fTime * m_afUnderwaterFog[2];
    }
    float fTime = (fGameHour - m_fSunsetHour) / (24.0f - m_fSunsetHour);
    return (1.0f - fTime) * m_afUnderwaterFog[2] + fTime * m_afUnderwaterFog[3];
}
