// The Update functions of the weathers without anything that falls or flies.
#include <game/weather_update.h>

static inline float GetWindLength(const NiPoint3& kWind) {
    if (kWind.x == NiPoint3::ZERO.x && kWind.y == NiPoint3::ZERO.y && kWind.z == NiPoint3::ZERO.z) return 0.0f;
    return kWind.Length();
}

void WeatherClear::Update(float fStrength, float fDeltaTime) {   // 0x00446de0
    PICK_WIND_SPEED(0, GetWindLength)
    BLOW_ALONG_Y(0)
    UpdateAmbientSound(this, fStrength, false);
}

void WeatherCloudy::Update(float fStrength, float fDeltaTime) {   // 0x00447b80
    PICK_WIND_SPEED(1, GetWindLength)
    BLOW_ALONG_Y(1)
    UpdateAmbientSound(this, fStrength, true);
}

void WeatherFoggy::Update(float fStrength, float fDeltaTime) {   // 0x00448990
    PICK_WIND_SPEED(2, GetWindLength)
    BLOW_ALONG_Y(2)
    UpdateAmbientSound(this, fStrength, true);
}

void WeatherOvercast::Update(float fStrength, float fDeltaTime) {   // 0x00449850
    PICK_WIND_SPEED(3, GetWindLength)
    BLOW_ALONG_Y(3)
    UpdateAmbientSound(this, fStrength, true);
}
