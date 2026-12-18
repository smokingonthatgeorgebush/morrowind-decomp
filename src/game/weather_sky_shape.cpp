// WeatherController: colouring a sky mesh.
#include <game/sky_shape.h>
#include <game/weather_controller.h>

void WeatherController::SetSkyShapeColor(SkyShape* pShape, NiColor kColor) {   // 0x0043ef10
    SkyVertexColor* pColor = pShape->m_pData->m_pColors;
    int iCount = pShape->m_pData->m_usVertices;
    for (int i = 0; i < iCount; ++i) {
        pColor->SetRed(kColor.r);
        pColor->SetGreen(kColor.g);
        pColor->SetBlue(kColor.b);
        ++pColor;
    }
    pShape->Slot3C();
    pShape->m_pData->MarkAsChanged();
}
