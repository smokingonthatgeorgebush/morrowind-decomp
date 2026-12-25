// Moon: its end, and where it is in the sky.
#include <math.h>
#include <game/weather_controller.h>
#include <ni/NiNode.h>

Moon::~Moon() {   // 0x00444d00
    m_spNode04 = 0;
    m_spNode08 = 0;
    m_spRoot = 0;
}

float Moon::GetPathPosition(unsigned int uiDay, float fGameHour) {   // 0x00446050
    float fPosition = 0.0f;
    float fRise = fmodf(uiDay * m_fDailyIncrement, 24.0f);
    float fHoursUp = (m_pController->m_fSunsetHour - m_pController->m_fSunriseHour) / m_fSpeed;
    if (fHoursUp > 23.0f) fHoursUp = 23.0f;
    float fSet = (float)fmod(fRise + fHoursUp, 24.0);
    if (fRise < fSet && fGameHour > fRise && fGameHour <= fSet) fPosition = (fGameHour - fRise) / fHoursUp;
    else if (fRise >= fSet && fGameHour > fRise) fPosition = (fGameHour - fRise) / fHoursUp;
    else if (fRise >= fSet && fGameHour <= fSet) fPosition = (24.0f - fRise + fGameHour) / fHoursUp;   // past midnight
    return fPosition;
}
