// MobileActor::HasFloorAt.
#include <math.h>
#include <game/actor.h>
#include <game/ai_position.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/ni_pick.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <game/world_controller.h>

bool IsWalkableSlope(const NiPoint3* pNormal);   // 0x005539b0
extern NiPick g_kFloorPick;                      // 0x007cfbf0

static inline Actor* GetActorOf(MobileActor* pMobile) { return (Actor*)pMobile->m_pReference->m_pBaseObject; }

// A direction with a destructor, which the original registers with atexit.
struct StaticDirection : public NiPoint3 {
    StaticDirection(float fX, float fY, float fZ) {
        x = fX;
        y = fY;
        z = fZ;
    }
    ~StaticDirection() {}
};

// All 474 bytes match (0x00528440), but it is not in build/units.json: the
// destructor stub of s_kDown (0x00528620, _$E8 here) has to be listed with it,
// and src/game/small_templates.cpp already lists that address.
// Looks down from the actor's height above the point for something to stand on,
// then at the land itself. Over water only a swimmer has a floor, or a walker
// that walks on water.
bool MobileActor::HasFloorAt(const NiPoint3* pPoint) {   // 0x00528440
    bool bResult = false;
    float fMaxDistance = g_pWorldController->GetFloatGameSetting(GMST_fFallDamageDistanceMin);
    NiPoint3 kNormal = NiPoint3::ZERO;
    NiPoint3 kStart;
    kStart = *pPoint;
    static StaticDirection s_kDown(0.0f, 0.0f, -1.0f);
    kStart.z += GetHeight();
    g_kFloorPick.m_ePickType = NiPick::FIND_ALL;
    g_kFloorPick.m_eSortType = NiPick::NO_SORT;
    if (PickNearbyReferences(&g_kFloorPick, kStart, s_kDown, fMaxDistance)) bResult = FoundUsableFloor();
    if (!g_pDataHandler->m_pCurrentInteriorCell && !bResult) {
        float fLandHeight = 0.0f;
        g_pDataHandler->GetLandHeightAtPosition(pPoint, &fLandHeight);
        if ((float)fabs(fLandHeight - pPoint->z) < fMaxDistance) {
            g_pDataHandler->GetLandNormalAtPosition(pPoint, &kNormal);
            if (IsWalkableSlope(&kNormal)) return true;
            if (fLandHeight < 0.0f
                && (GetActorOf(this)->CanSwim() || (GetActorOf(this)->CanWalk() && IsAboveWaterSurface(this)))) {
                bResult = true;
            }
        }
    }
    g_kFloorPick.ClearResults();
    g_kFloorPick.m_spRoot = 0;
    return bResult;
}
