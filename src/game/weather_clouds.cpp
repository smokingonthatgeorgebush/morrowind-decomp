// WeatherController::UpdateClouds: the current clouds fade into the next.
#include <game/weather_controller.h>
#include <ni/NiNode.h>

void WeatherController::UpdateClouds(float fDeltaTime) {
    NiNode* pNextShape = (NiNode*)m_apTriShapes[2];
    if (m_fTransitionScalar == 0.0f) {
        pNextShape->SetAppCulled(true);
        UpdateCloudLayer(fDeltaTime, m_apTriShapes[1], ((WeatherClouds*)m_pCurrentWeather)->m_pCloudTexture, 1.0f);
    } else {
        pNextShape->SetAppCulled(false);
        float fPercent;
        if (m_fTransitionScalar < ((WeatherClouds*)m_pNextWeather)->m_fCloudsMaxPercent) {
            fPercent = m_fTransitionScalar / ((WeatherClouds*)m_pNextWeather)->m_fCloudsMaxPercent;
        } else {
            fPercent = 1.0f;
        }
        UpdateCloudLayer(fDeltaTime, m_apTriShapes[1], ((WeatherClouds*)m_pCurrentWeather)->m_pCloudTexture, 1.0f - fPercent);
        UpdateCloudLayer(fDeltaTime, m_apTriShapes[2], ((WeatherClouds*)m_pNextWeather)->m_pCloudTexture, fPercent);
    }
}
