// The distance from the player to a point.
#include <math.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

float GetDistanceToPlayer(float fX, float fY, float fZ) {
    NiPoint3* pPosition = g_pWorldController->GetMobilePlayer()->GetReferencePosition();
    float fDeltaX = pPosition->x - fX;
    float fDeltaY = pPosition->y - fY;
    float fDeltaZ = pPosition->z - fZ;
    return (float)sqrt(fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ);
}
