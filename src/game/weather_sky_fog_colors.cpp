// WeatherController: the colours of the sky and the fog at each hour.
#include <game/weather_controller.h>

// A sunrise or sunset goes through its own colour: the first half blends
// towards it, the second half away from it.
void WeatherController::UpdateSkyAndFogColors(float fGameHour) {   // 0x0043e000
    float fSkySunriseStart = m_fSunriseHour - m_afTransitionTimes[8];
    float fSkySunriseLength = m_afTransitionTimes[9] + m_fSunriseDuration + m_afTransitionTimes[8];
    float fSkySunsetStart = m_fSunsetHour - m_afTransitionTimes[10];
    float fSkySunsetLength = m_afTransitionTimes[11] + m_fSunsetDuration + m_afTransitionTimes[10];
    float fFogSunriseStart = m_fSunriseHour - m_afTransitionTimes[4];
    float fFogSunriseLength = m_afTransitionTimes[5] + m_fSunriseDuration + m_afTransitionTimes[4];
    float fFogSunsetStart = m_fSunsetHour - m_afTransitionTimes[6];
    float fFogSunsetLength = m_afTransitionTimes[7] + m_fSunsetDuration + m_afTransitionTimes[6];

    float fBlend;
    WeatherColor kSkyChange;
    if (fGameHour > fSkySunriseStart && fGameHour <= fSkySunriseLength * 0.5f + fSkySunriseStart) {
        fBlend = (fGameHour - fSkySunriseStart) / (fSkySunriseLength * 0.5f);
        kSkyChange = GetSkySunriseColor() - GetSkyNightColor();
        kSkyChange *= fBlend;
        m_kCurrentSkyColor = GetSkyNightColor() + kSkyChange;
    }
    if (fGameHour > fSkySunriseLength * 0.5f + fSkySunriseStart && fGameHour <= fSkySunriseLength + fSkySunriseStart) {
        fBlend = (fGameHour - (fSkySunriseLength * 0.5f + fSkySunriseStart)) / (fSkySunriseLength * 0.5f);
        kSkyChange = GetSkyDayColor() - GetSkySunriseColor();
        kSkyChange *= fBlend;
        m_kCurrentSkyColor = GetSkySunriseColor() + kSkyChange;
    }
    if (fGameHour > fSkySunsetStart && fGameHour <= fSkySunsetLength * 0.5f + fSkySunsetStart) {
        fBlend = (fGameHour - fSkySunsetStart) / (fSkySunsetLength * 0.5f);
        kSkyChange = GetSkySunsetColor() - GetSkyDayColor();
        kSkyChange *= fBlend;
        m_kCurrentSkyColor = GetSkyDayColor() + kSkyChange;
    }
    if (fGameHour > fSkySunsetLength * 0.5f + fSkySunsetStart && fGameHour <= fSkySunsetLength + fSkySunsetStart) {
        fBlend = (fGameHour - (fSkySunsetLength * 0.5f + fSkySunsetStart)) / (fSkySunsetLength * 0.5f);
        kSkyChange = GetSkyNightColor() - GetSkySunsetColor();
        kSkyChange *= fBlend;
        m_kCurrentSkyColor = GetSkySunsetColor() + kSkyChange;
    }

    WeatherColor kFogChange;
    if (fGameHour > fFogSunriseStart && fGameHour <= fFogSunriseLength * 0.5f + fFogSunriseStart) {
        fBlend = (fGameHour - fFogSunriseStart) / (fFogSunriseLength * 0.5f);
        kFogChange = GetFogSunriseColor() - GetFogNightColor();
        kFogChange *= fBlend;
        m_kCurrentFogColor = GetFogNightColor() + kFogChange;
    }
    if (fGameHour > fFogSunriseLength * 0.5f + fFogSunriseStart && fGameHour <= fFogSunriseLength + fFogSunriseStart) {
        fBlend = (fGameHour - (fFogSunriseLength * 0.5f + fFogSunriseStart)) / (fFogSunriseLength * 0.5f);
        kFogChange = GetFogDayColor() - GetFogSunriseColor();
        kFogChange *= fBlend;
        m_kCurrentFogColor = GetFogSunriseColor() + kFogChange;
    }
    if (fGameHour > fFogSunsetStart && fGameHour <= fFogSunsetLength * 0.5f + fFogSunsetStart) {
        fBlend = (fGameHour - fFogSunsetStart) / (fFogSunsetLength * 0.5f);
        kFogChange = GetFogSunsetColor() - GetFogDayColor();
        kFogChange *= fBlend;
        m_kCurrentFogColor = GetFogDayColor() + kFogChange;
    }
    if (fGameHour > fFogSunsetLength * 0.5f + fFogSunsetStart && fGameHour <= fFogSunsetLength + fFogSunsetStart) {
        fBlend = (fGameHour - (fFogSunsetLength * 0.5f + fFogSunsetStart)) / (fFogSunsetLength * 0.5f);
        kFogChange = GetFogNightColor() - GetFogSunsetColor();
        kFogChange *= fBlend;
        m_kCurrentFogColor = GetFogSunsetColor() + kFogChange;
    }

    if (fGameHour > fSkySunriseLength + fSkySunriseStart && fGameHour <= fSkySunsetStart) {
        m_kCurrentSkyColor = GetSkyDayColor();
    }
    if (fGameHour > fSkySunsetLength + fSkySunsetStart || fGameHour <= fSkySunriseStart) {
        m_kCurrentSkyColor = GetSkyNightColor();
    }
    if (fGameHour > fFogSunriseLength + fFogSunriseStart && fGameHour <= fFogSunsetStart) {
        m_kCurrentFogColor = GetFogDayColor();
    }
    if (fGameHour > fFogSunsetLength + fFogSunsetStart || fGameHour <= fFogSunriseStart) {
        m_kCurrentFogColor = GetFogNightColor();
    }

    SetSkyColors(m_kCurrentSkyColor, m_kCurrentFogColor);
}
