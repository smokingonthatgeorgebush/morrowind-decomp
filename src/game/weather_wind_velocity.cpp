// WeatherController::GetWindVelocity, on its own because its caller
// GetWindSpeed (weather_wind.cpp) has its own copy inlined.
#include <game/weather_wind.h>

WindVector& WeatherController::GetWindVelocity(WindVector& kResult) {   // 0x00441fe0
    WindVector kWind;
    if (m_pNextWeather && !NEXT_WIND(this).Equals(NO_WIND)) {
        WindVector kCurrent, kNext, kSum;
        kWind = Add(kSum, Scale(kCurrent, CURRENT_WIND(this), 1.0f - m_fTransitionScalar),
                    Scale(kNext, NEXT_WIND(this), m_fTransitionScalar));
    } else {
        kWind = CURRENT_WIND(this);
    }
    kResult = kWind;
    return kResult;
}
