// Where an actor can go, and the pick that looks for the floor. Working names.
#include <game/actor.h>
#include <game/ai_position.h>
#include <game/mobile.h>
#include <game/ni_pick.h>
#include <game/reference.h>
#include <game/vector3.h>

extern NiPick g_kFloorPick;   // 0x007cfbf0

void InitFloorPick() {   // 0x0053ad30
    g_kFloorPick.m_ePickType = NiPick::FIND_ALL;
    g_kFloorPick.m_eSortType = NiPick::SORT;
    g_kFloorPick.m_eIntersectType = NiPick::TRIANGLE_INTERSECT;
    g_kFloorPick.m_bFrontOnly = false;
    g_kFloorPick.m_bReturnTexture = false;
    g_kFloorPick.m_bReturnNormal = false;
    g_kFloorPick.m_bReturnColor = false;
    g_kFloorPick.m_bReturnSmoothNormal = false;
    g_kFloorPick.m_bObserveAppCullFlag = true;
}

Vector3 GetPointOrOrigin(const NiPoint3* pPoint) {   // 0x0053af40
    NiPoint3 kResult;
    kResult = NiPoint3::ZERO;
    if (pPoint) kResult = *pPoint;
    return kResult;
}

// An actor that swims or flies but isn't doing so at the moment only needs to
// be able to.
bool CanTravelTo(MobileActor* pActor, const NiPoint3* pPoint) {   // 0x0053b620
    if (pActor->IsPureSwimmer() && pActor->CanSwimAt(pPoint)) return true;
    if ((pActor->IsPureFlyer() || pActor->GetMovementBit(13)) && pActor->CanFlyAt(pPoint)) return true;
    if (!pActor->IsPureSwimmer() && pActor->GetMovementSwimming() && ((Actor*)pActor->m_pReference->m_pBaseObject)->CanSwim()) return true;
    if (!pActor->IsPureFlyer() && pActor->GetMovementBit(13) && ((Actor*)pActor->m_pReference->m_pBaseObject)->CanFly()) return true;
    if (((Actor*)pActor->m_pReference->m_pBaseObject)->CanWalk() && pActor->CanWalkAt(pPoint)) return true;
    return false;
}
