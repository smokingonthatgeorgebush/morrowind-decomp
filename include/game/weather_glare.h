// How much sun the weather lets through (its Glare View setting), blended
// during a change of weather. Working name; inlined into its callers.
#ifndef GAME_WEATHER_GLARE_H
#define GAME_WEATHER_GLARE_H

#include <game/weather_controller.h>

static inline float GetGlareView(WeatherController* pController) {
    if (pController->m_fTransitionScalar == 0.0f) return pController->m_pCurrentWeather->m_fGlareView;
    if (pController->m_pNextWeather->m_fCloudsMaxPercent < pController->m_fTransitionScalar) {
        return pController->m_pNextWeather->m_fGlareView;
    }
    float fPercent = pController->m_fTransitionScalar / pController->m_pNextWeather->m_fCloudsMaxPercent;
    return (1.0f - fPercent) * pController->m_pCurrentWeather->m_fGlareView +
           fPercent * pController->m_pNextWeather->m_fGlareView;
}

#endif // GAME_WEATHER_GLARE_H
