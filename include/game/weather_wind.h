// What the wind functions share. Working names.
#ifndef GAME_WEATHER_WIND_H
#define GAME_WEATHER_WIND_H

#include <game/weather_controller.h>
#include <ni/NiPoint3.h>

#define CURRENT_WIND(pController) (*(WindVector*)(pController)->m_afWindVelocityCurrWeather)
#define NEXT_WIND(pController) (*(WindVector*)(pController)->m_afWindVelocityNextWeather)
#define NO_WIND (*(const WindVector*)&NiPoint3::ZERO)

static inline WindVector& Scale(WindVector& kResult, const WindVector& kVector, float fScale) {
    kResult.WindVector::WindVector(kVector.x * fScale, kVector.y * fScale, kVector.z * fScale);
    return kResult;
}

static inline WindVector& Add(WindVector& kResult, const WindVector& kA, const WindVector& kB) {
    kResult.WindVector::WindVector(kA.x + kB.x, kA.y + kB.y, kA.z + kB.z);
    return kResult;
}

#endif // GAME_WEATHER_WIND_H
