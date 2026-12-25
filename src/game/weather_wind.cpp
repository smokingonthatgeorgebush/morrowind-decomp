// WeatherController::GetWindSpeed: how hard the wind blows now.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/weather_wind.h>

// WeatherController::GetWindVelocity as inlined here: the comparison is a call.
static inline void BlendWind(WeatherController* pController, WindVector& kResult) {
    WindVector kWind;
    if (pController->m_pNextWeather && !(NEXT_WIND(pController) == NO_WIND)) {
        WindVector kCurrent, kNext, kSum;
        kWind = Add(kSum, Scale(kCurrent, CURRENT_WIND(pController), 1.0f - pController->m_fTransitionScalar),
                    Scale(kNext, NEXT_WIND(pController), pController->m_fTransitionScalar));
    } else {
        kWind = CURRENT_WIND(pController);
    }
    kResult = kWind;
}

float WeatherController::GetWindSpeed() {   // 0x004420e0
    if (g_pDataHandler->m_pCurrentInteriorCell && !g_pDataHandler->m_pCurrentInteriorCell->BehavesAsExterior()) return 0.0f;
    if (m_bInactivateWeather) return 0.0f;
    WindVector kWind;
    BlendWind(this, kWind);
    if (kWind.Equals(NO_WIND)) return 0.0f;
    return kWind.Length();
}
