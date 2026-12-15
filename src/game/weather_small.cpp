// WeatherController and thunder weather: small accessors and sound handling.
#include <game/sound.h>
#include <game/weather_controller.h>

int WeatherController::GetNextWeatherIndex() {
    if (m_pNextWeather) return m_pNextWeather->m_iIndex;
    return -1;
}

void WeatherController::UpdateMoons(int iArg) {
    m_pMoonSecunda->FUN_00444e20(iArg);
    m_pMoonMasser->FUN_00444e20(iArg);
}

void WeatherWithThunder::StopAmbientSound() {
    m_bSoundPlaying = false;
    m_bThunderPlaying = false;
    if (m_pSound) {
        m_pSound->Stop();
        m_pSound->Release(0);
    }
    if (m_pThunderSound) {
        m_pThunderSound->Stop();
        m_pThunderSound->Release(0);
    }
}

// NOT MATCHING YET (0x00442570): the sunglare fader strength at an hour (0
// outside sunrise..sunset, else (1 - distance from midday / half span) times the
// fader maximum). Matches except for one instruction pair: for the morning half
// the original computes the span as `fld sunrise; fsubr middle`, ours as
// `fld middle; fsub sunrise`. Tried a negated reversed difference, a span local
// and a zero-minus form.
