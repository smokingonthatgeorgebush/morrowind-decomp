// WeatherController::UpdateCloudLayer: the clouds drift by moving the texture.
#include <game/sky_shape.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>

static inline float GetDeltaTime(WorldController* pWorldController) { return pWorldController->m_fDeltaTime; }

void WeatherController::UpdateCloudLayer(float fDeltaTime, void* pLayer, float fCloudSpeed, float fAlpha) {   // 0x0043ed00
    SkyShape* pShape = (SkyShape*)pLayer;
    SkyTextureCoords* pCoords = pShape->m_pData->m_pTextureCoords;
    float fDistance;
    if (m_bTimescaleClouds) {
        // By game time: GetGameHoursPassed is how many game hours the frame took.
        fDistance = g_pWorldController->GetGameHoursPassed() * fDeltaTime * fCloudSpeed * 30.0f;
    } else {
        fDistance = GetDeltaTime(g_pWorldController) * fDeltaTime * fCloudSpeed * 0.5f;
    }
    int iCount = pShape->m_pData->m_usVertices;
    bool bWrap = false;
    int i;
    for (i = 0; i < iCount; ++i) {
        pCoords[i].v += fDistance;
        if (pCoords[i].v >= 4.0f) bWrap = true;
    }
    if (bWrap) {
        for (i = 0; i < iCount; ++i) pCoords[i].v -= 4.0f;
    }
    pShape->Slot3C();
    pShape->m_pData->MarkAsChanged();
    SetCloudLayerAlpha(pShape, fAlpha);
}
