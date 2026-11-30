// TES3 WeatherController.
#include <mw/common.h>

class Weather {
public:
    char m_pad00[4];
    int m_iIndex;   // +0x04
};

class WeatherController {
public:
    int GetCurrentWeatherIndex();
    char m_pad00[0x3C];
    Weather* m_pCurrentWeather;   // +0x3C
};

int WeatherController::GetCurrentWeatherIndex() {
    if (m_pCurrentWeather) return m_pCurrentWeather->m_iIndex;
    return -1;
}
