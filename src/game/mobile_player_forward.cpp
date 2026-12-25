// Finding a place next to the player.
#include <game/mobile.h>
#include <game/mobile_place.h>
#include <game/world_controller.h>

NiPoint3* GetPlacePositionNearPlayer(NiPoint3* pResult, PhysicalObject* pObject, float fDistance, int iDirection) {   // 0x0045d460
    GetPlacePositionNear(pResult, g_pWorldController->GetMobilePlayer(), pObject, fDistance, iDirection);
    return pResult;
}
