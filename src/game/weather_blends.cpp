// WeatherController: values blended between the current and next weather.
// Function names are working names.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/weather_controller.h>
#include <ni/NiPoint3.h>

static inline bool IsZeroVector(const NiPoint3& kVector) {
    return kVector.x == NiPoint3::ZERO.x && kVector.y == NiPoint3::ZERO.y && kVector.z == NiPoint3::ZERO.z;
}

float WeatherController::GetBlendedUnknown100() {   // 0x004422b0
    Cell* pCell = g_pDataHandler->m_pCurrentInteriorCell;
    if (pCell && !pCell->BehavesAsExterior()) return 0.0f;
    float fResult = 0.0f;
    if (m_pCurrentWeather) {
        if (m_pNextWeather && !IsZeroVector(*(NiPoint3*)m_afWindVelocityNextWeather)) {
            fResult = (1.0f - m_fTransitionScalar) * m_pCurrentWeather->m_fUnknown100 +
                      m_pNextWeather->m_fUnknown100 * m_fTransitionScalar;
        } else {
            fResult = m_pCurrentWeather->m_fUnknown100;
        }
    }
    return fResult;
}
