// TES3::Region: picking the weather from the region's chances.
#include <stdlib.h>
#include <game/region.h>

// NOT MATCHING YET (0x004812a0): only this/esi and the chance/edi registers
// are swapped.
void Region::RandomizeWeather() {
    unsigned int uiRoll = rand() % 100;
    unsigned int uiSum = 0;
    for (unsigned int i = 0; i < 10; i++) {
        uiSum += m_acWeatherChances[i];
        if (uiRoll < uiSum) {
            SetCurrentWeather(i);
            break;
        }
    }
    SetObjectModified(true);
}
