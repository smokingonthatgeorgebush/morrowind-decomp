// WeatherController: the schedule of the next weather change.
#include <game/weather_controller.h>

bool WeatherController::UpdateWeatherSchedule(float fHour) {
    if (m_iDaysRemaining < 0) m_iDaysRemaining = 0;
    if (fHour > m_fHoursRemaining && m_iDaysRemaining == 0) {
        m_fHoursRemaining = m_fHoursBetweenWeatherChanges + m_fHoursRemaining;
        while (m_fHoursRemaining >= 24.0f) {
            m_fHoursRemaining -= 24.0f;
            m_iDaysRemaining++;
        }
        return true;
    }
    return false;
}

float WeatherController::GetPrecipitationTilt() {
    Weather* pNext = m_pNextWeather;
    if (pNext && (pNext == m_apWeathers[4] || pNext == m_apWeathers[5] || pNext == m_apWeathers[8])) {
        Weather* pCurrent = m_pCurrentWeather;
        if (pCurrent == m_apWeathers[4] || pCurrent == m_apWeathers[5] || pCurrent == m_apWeathers[8]) {
            return (1.0f - m_fTransitionScalar) * pCurrent->m_fPrecipitationTilt + pNext->m_fPrecipitationTilt * m_fTransitionScalar;
        }
        return pNext->m_fPrecipitationTilt;
    }
    Weather* pCurrent = m_pCurrentWeather;
    if (pCurrent == m_apWeathers[4] || pCurrent == m_apWeathers[5] || pCurrent == m_apWeathers[8]) return pCurrent->m_fPrecipitationTilt;
    return 0.0f;
}

int WeatherController::GetMoonPhaseStep(int iMoon) {
    int iStep = -1;
    switch (iMoon) {
    case 0:
        goto Phase;
    case 1:
    Phase:
        iStep = 0;
        switch (m_pMoonSecunda->m_iPhase) {
        case 0: return 0;
        case 1: return 1;
        case 7: return 1;
        case 2: return 2;
        case 6: return 2;
        case 3: return 3;
        case 5: return 3;
        case 4: return 4;
        }
    }
    return iStep;
}

// A storm blows while its weather is on, and during a change while there is more
// of it than its threshold.
#define RETURN_IF_STORM(Storm, iWeather)                                                                        \
    if ((m_pCurrentWeather ? m_pCurrentWeather->m_iIndex : -1) == iWeather) {                                   \
        if (m_fTransitionScalar <= 0.0f || m_fTransitionScalar >= 1.0f) return true;                            \
        if (1.0f - m_fTransitionScalar > ((Storm*)m_pCurrentWeather)->m_fStormThreshold) return true;           \
    }                                                                                                           \
    if (m_pNextWeather && m_pNextWeather->m_iIndex == iWeather &&                                               \
        ((Storm*)m_pNextWeather)->m_fStormThreshold < m_fTransitionScalar) {                                    \
        return true;                                                                                            \
    }

bool WeatherController::IsStormBlowing() {   // 0x00452dc0
    RETURN_IF_STORM(WeatherAshstorm, 6)
    RETURN_IF_STORM(WeatherBlight, 7)
    RETURN_IF_STORM(WeatherBlizzard, 9)
    return false;
}
