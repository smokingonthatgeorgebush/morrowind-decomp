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

float WeatherController::GetPrecipitationAmount() {
    Weather* pNext = m_pNextWeather;
    if (pNext && (pNext == m_apWeathers[4] || pNext == m_apWeathers[5] || pNext == m_apWeathers[8])) {
        Weather* pCurrent = m_pCurrentWeather;
        if (pCurrent == m_apWeathers[4] || pCurrent == m_apWeathers[5] || pCurrent == m_apWeathers[8]) {
            return (1.0f - m_fTransitionScalar) * pCurrent->m_fPrecipitationAmount + pNext->m_fPrecipitationAmount * m_fTransitionScalar;
        }
        return pNext->m_fPrecipitationAmount;
    }
    Weather* pCurrent = m_pCurrentWeather;
    if (pCurrent == m_apWeathers[4] || pCurrent == m_apWeathers[5] || pCurrent == m_apWeathers[8]) return pCurrent->m_fPrecipitationAmount;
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
