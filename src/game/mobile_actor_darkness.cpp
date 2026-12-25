// TES3::MobileActor: whether it needs a light.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>
#include <ni/NiLight.h>

struct LightLevel : public NiColor {
    LightLevel(float fRed, float fGreen, float fBlue) { r = fRed; g = fGreen; b = fBlue; }
};

// MobileActor::GetCell, which the original inlines here.
static inline Cell* FindCell(MobileActor* pActor) {
    ReferenceList* pList = pActor->m_pReference->GetOwningCollection();
    Cell* pCell = 0;
    if (pList) pCell = pList->m_pCell;
    if (!pCell && pActor == g_pWorldController->GetMobilePlayer()) pCell = g_pDataHandler->GetCurrentCell();
    return pCell;
}

// Adds up the ambient light's red, green and blue. The player's night eye makes
// it darker for everyone. After eight in the evening it takes more light.
bool MobileActor::IsInDarkness() {   // 0x00524d00
    LightLevel kLight(0.0f, 0.0f, 0.0f);
    bool bDark = false;
    float fHour = g_pWorldController->m_pGvarGameHour->m_fValue;
    float fNightEye = g_pWorldController->GetMobilePlayer()->GetNightEye() * 3.0f;
    if (!g_pDataHandler->m_pCurrentInteriorCell) {
        NiColor* pSkyLight = &((NiLight*)g_pWorldController->m_pWeatherController->m_pSkyLight)->m_kAmbient;
        kLight.r = pSkyLight->r;
        kLight.g = pSkyLight->g;
        kLight.b = pSkyLight->b;
        if (fHour > 20.0f) {
            if (kLight.b + kLight.g + kLight.r - fNightEye < 1.2f) bDark = true;
        } else {
            if (kLight.b + kLight.g + kLight.r - fNightEye < 0.6f) bDark = true;
        }
    } else {
        Cell* pCell = FindCell(this);
        if (!(pCell->m_uiCellFlags & 4)) {   // resting is not illegal
            pCell->GetAmbientColor(&kLight);
            if (kLight.b + kLight.g + kLight.r - fNightEye < 0.8f) bDark = true;
        }
    }
    return bDark;
}
