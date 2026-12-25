// WeatherController::SetSkyDomePosition: the sky follows the camera.
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/vector3.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// NiPoint3 with operators the compiler inlines here. Working name.
struct SkyPoint {
    SkyPoint() {}
    SkyPoint(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    SkyPoint& operator=(const SkyPoint& kPoint) {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }
    SkyPoint operator+(const SkyPoint& kPoint) const { return SkyPoint(x + kPoint.x, y + kPoint.y, z + kPoint.z); }
    float x;
    float y;
    float z;
};

// And with an assignment that is a call.
struct SkyRootPoint {
    SkyRootPoint& operator=(const SkyRootPoint& kPoint);   // 0x0040a7e0
    float x;
    float y;
    float z;
};

#define PLAYER_POSITION() (*g_pWorldController->GetMobilePlayer()->GetReferencePosition())

void WeatherController::SetSkyDomePosition(NiPoint3 kCamera) {   // 0x0043b8e0
    NiPoint3& kDome = *(NiPoint3*)m_afSkyDomePosition;
    kDome = kCamera;
    *(SkyRootPoint*)&NODE_TRANSFORM(m_spSkyRoot)->m_kLocalPosition = *(SkyRootPoint*)&kDome;
    m_spSkyRoot->Update(0.0f, false, true);
    *(SkyPoint*)&NODE_TRANSFORM(m_pSunGlare)->m_kLocalPosition =
        *(SkyPoint*)&kCamera + *(SkyPoint*)&NODE_TRANSFORM(m_pSunVis)->m_kLocalPosition;
    m_pSunGlare->Update(0.0f, false, true);
    if (g_pWorldController->GetMobilePlayer()) {
        NODE_TRANSFORM(m_spAshCloud)->m_kLocalPosition = PLAYER_POSITION();
        NODE_TRANSFORM(m_spBlightCloud)->m_kLocalPosition = PLAYER_POSITION();
        NODE_TRANSFORM(m_spBlizzard)->m_kLocalPosition = PLAYER_POSITION();
    }
    if (IsStormBlowing()) m_spStormRoot->Update(0.0f, false, true);
    if (IsPrecipitating(1)) m_spRainRoot->Update(0.0f, false, true);
    if (IsPrecipitating(5)) m_spSnowRoot->Update(0.0f, false, true);
}
