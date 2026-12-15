// WorldController: the start values of the frame timing fields.
#include <string.h>
#include <windows.h>
#include <game/world_controller.h>

WorldController* WorldController::InitTiming() {
    memset(&m_iFramesSinceLastFPSMeasure, 0, 0x30);
    m_iFramesPerFPSMeasure = 3;
    m_fLightFlickerSimTickRate = 15.0f;
    m_fMinFPS = 5.0f;
    m_fMaxFPS = 85.0f;
    DWORD uiNow = timeGetTime();
    m_uiSystemTimeMillis = uiNow;
    m_uiLastFrameTimeMillis = uiNow;
    m_uiLastFPSMeasureTimeMillis = uiNow;
    return this;
}
