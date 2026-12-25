// WeatherController: the sun's glare over the day.
#include <game/weather_controller.h>

float WeatherController::GetSunGlareFade(float fGameHour) {   // 0x00442570
    float fNoon = (GetSunsetHour() - GetSunriseHour()) * 0.5f + GetSunriseHour();
    if (GetSunriseHour() <= fGameHour && GetSunsetHour() >= fGameHour) {
        float fFade;
        if (fGameHour <= fNoon) {
            fFade = 1.0f - (fNoon - fGameHour) / (fNoon - GetSunriseHour());
        } else {
            fFade = 1.0f - (fGameHour - fNoon) / (GetSunsetHour() - fNoon);
        }
        if (fFade > 0.0f) return fFade * m_fSunglareFaderMax;
    }
    return 0.0f;
}
