// A free place for an object beside an actor or a reference: PlaceAtPC,
// PlaceAtMe and summoned creatures.
#include <math.h>
#include <stdlib.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/mobile_place.h>
#include <game/ni_pick.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

#define DEG_TO_RAD 0.017453292f

extern float g_fPlayerEyeHeight;   // 0x007d1558: 124 times the race's height; working name

// The sides an object can be put on.
enum PlaceSide {
    PLACE_IN_FRONT = 0,
    PLACE_BEHIND = 1,
    PLACE_LEFT = 2,
    PLACE_RIGHT = 3,
    PLACE_SIDE_NUM = 4,
    PLACE_NEXT_SIDE = 5   // the one after the side used last
};

static float s_afSideAngles[PLACE_SIDE_NUM] = { 0.0f, 180.0f, 270.0f, 90.0f };   // 0x0078847c: in degrees
static int s_iLastSide = PLACE_LEFT;                                             // 0x0078848c

bool GetPlaceOnSideOfMobile(MobileObject* pMobile, NiPick* pPick, float fDistance, float fWidth, int iSide, NiPoint3* pResult);
bool GetPlaceOnSideOfReference(Reference* pReference, NiPick* pPick, float fDistance, float fWidth, int iSide, NiPoint3* pResult);

static inline void InitPick(NiPick& kPick, NiNode* pRoot) {
    kPick.m_ePickType = NiPick::FIND_ALL;
    kPick.m_eSortType = NiPick::SORT;
    kPick.m_eIntersectType = NiPick::TRIANGLE_INTERSECT;
    kPick.m_bFrontOnly = true;
    kPick.m_bReturnTexture = false;
    kPick.m_bReturnNormal = false;
    kPick.m_bReturnColor = false;
    kPick.m_bReturnSmoothNormal = false;
    kPick.m_bObserveAppCullFlag = true;
    kPick.m_spRoot = pRoot;
}

// Clockwise from the front.
static inline int GetNextSide(int iSide) {
    if (iSide == PLACE_IN_FRONT) return PLACE_RIGHT;
    if (iSide == PLACE_RIGHT) return PLACE_BEHIND;
    if (iSide == PLACE_BEHIND) return PLACE_LEFT;
    return PLACE_IN_FRONT;
}

// Moves the place down to what is below it.
static inline void DropToGround(NiPoint3& kPosition, PhysicalObject* pObject, float fDistance) {
    Reference* pBelow = 0;
    NiPoint3 kOrigin;
    kOrigin = kPosition;
    kOrigin.z += fDistance;
    NiPoint3 kDown(0.0f, 0.0f, -1.0f);
    MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
    NiPoint3 kPoint;
    if (pInput->FindDropPoint(pObject, &kOrigin, &kDown, fDistance * 2, &kPoint, &pBelow)) kPosition = kPoint;
}

static inline void RaiseToEyes(NiPoint3& kEyes, const NiPoint3& kFeet) {
    kEyes = kFeet;
    kEyes.z += g_fPlayerEyeHeight;
}

// Whether there is no drop at the place that would hurt, by the land there.
static inline bool IsLandNear(const NiPoint3& kPlace, float fHeight, float fMaxFall) {
    float fLand = 0.0f;
    return !g_pDataHandler->GetLandHeightAtPosition(&kPlace, &fLand) || !(fLand < fHeight) || fHeight - fLand < fMaxFall;
}

static inline bool HasFloor(NiPick* pPick, const NiPoint3& kPlace, float fMaxFall) {
    NiPoint3 kDown(0.0f, 0.0f, -1.0f);
    pPick->PickObjects(kPlace, kDown, false, fMaxFall);
    return pPick->m_kResults.m_uiESize != 0;
}

NiPoint3* GetPlacePositionNear(NiPoint3* pResult, MobileObject* pMobile, PhysicalObject* pObject, float fDistance,
                               int iDirection) {   // 0x0045d490
    NiNode* pRoot = g_pDataHandler->m_pWorldObjectRoot;
    NiPick kPick;
    InitPick(kPick, pRoot);
    NiPoint3 kPosition(0.0f, 0.0f, 0.0f);
    bool bFound = false;
    int iSide = iDirection;
    if (iSide == PLACE_NEXT_SIDE) iSide = GetNextSide(s_iLastSide);
    float fWidth = __max(pObject->GetBoundingBoxMax().y - pObject->GetBoundingBoxMin().y,
                         pObject->GetBoundingBoxMax().x - pObject->GetBoundingBoxMin().x);
    for (int i = 0; i < PLACE_SIDE_NUM && !bFound; i++) {
        bFound = GetPlaceOnSideOfMobile(pMobile, &kPick, fDistance, fWidth, iSide, &kPosition);
        if (!bFound) iSide = GetNextSide(iSide);
    }
    if (bFound) DropToGround(kPosition, pObject, fDistance);
    else kPosition = *pMobile->GetReferencePosition();
    if (iDirection == PLACE_NEXT_SIDE) s_iLastSide = iSide;
    *pResult = kPosition;
    return pResult;
}

// Nothing may be in the way at eye height, and the ground there may not be too
// far below.
// NOT MATCHING YET (0x0045d7a0): 10 bytes. The original points kDirection down
// for the floor check, where HasFloor has its own vector. Doing that here moves
// kDirection to the first stack slot, as one use too many is counted for it;
// about 3,000 forms of the copies, sums and tests did not change that.
bool GetPlaceOnSideOfMobile(MobileObject* pMobile, NiPick* pPick, float fDistance, float fWidth, int iSide, NiPoint3* pResult) {   // 0x0045d7a0
    bool bFound = false;
    NiPoint3 kEyes, kPosition;
    kPosition = *pMobile->GetReferencePosition();
    RaiseToEyes(kEyes, kPosition);
    float fAngle = s_afSideAngles[iSide] * DEG_TO_RAD + pMobile->GetFacing();
    NiPoint3 kDirection((float)sin(fAngle), (float)cos(fAngle), 0.0f);
    pPick->PickObjects(kEyes, kDirection, false, fWidth + fDistance);
    if (pPick->m_kResults.m_uiESize == 0) {
        float fMaxFall = g_pWorldController->GetFloatGameSetting(GMST_fFallDamageDistanceMin);
        NiPoint3 kOffset(kDirection.x * fDistance, kDirection.y * fDistance, kDirection.z * fDistance);
        NiPoint3 kPlace(kPosition.x + kOffset.x, kPosition.y + kOffset.y, kPosition.z + kOffset.z);
        RaiseToEyes(kEyes, kPlace);
        if ((!g_pDataHandler->m_pCurrentInteriorCell && IsLandNear(kEyes, kPosition.z, fMaxFall))
            || HasFloor(pPick, kEyes, fMaxFall)) {
            pResult->x = kEyes.x;
            pResult->y = kEyes.y;
            pResult->z = kPosition.z;
            bFound = true;
        }
    }
    return bFound;
}

NiPoint3* GetPlacePosition(NiPoint3* pResult, Reference* pReference, PhysicalObject* pObject, float fDistance,
                           int iDirection) {   // 0x0045d960
    NiNode* pRoot = g_pDataHandler->m_pWorldObjectRoot;
    NiPick kPick;
    InitPick(kPick, pRoot);
    NiPoint3 kPosition(0.0f, 0.0f, 0.0f);
    bool bFound = false;
    int iSide = iDirection;
    if (iSide == PLACE_NEXT_SIDE) iSide = GetNextSide(s_iLastSide);
    float fWidth = __max(pObject->GetBoundingBoxMax().y - pObject->GetBoundingBoxMin().y,
                         pObject->GetBoundingBoxMax().x - pObject->GetBoundingBoxMin().x);
    for (int i = 0; i < PLACE_SIDE_NUM && !bFound; i++) {
        bFound = GetPlaceOnSideOfReference(pReference, &kPick, fDistance, fWidth, iSide, &kPosition);
        if (!bFound) iSide = GetNextSide(iSide);
    }
    if (bFound) DropToGround(kPosition, pObject, fDistance);
    else kPosition = pReference->m_kPosition;
    if (iDirection == PLACE_NEXT_SIDE) s_iLastSide = iSide;
    *pResult = kPosition;
    return pResult;
}

// NOT MATCHING YET (0x0045dc60): 37 bytes, for the same reason; the eye height
// is also stored later than here.
bool GetPlaceOnSideOfReference(Reference* pReference, NiPick* pPick, float fDistance, float fWidth, int iSide, NiPoint3* pResult) {   // 0x0045dc60
    bool bFound = false;
    NiPoint3 kEyes, kPosition;
    kPosition = pReference->m_kPosition;
    RaiseToEyes(kEyes, kPosition);
    float fAngle = s_afSideAngles[iSide] * DEG_TO_RAD + pReference->m_kOrientation.z;
    NiPoint3 kDirection((float)sin(fAngle), (float)cos(fAngle), 0.0f);
    pPick->PickObjects(kEyes, kDirection, false, fWidth + fDistance);
    if (pPick->m_kResults.m_uiESize == 0) {
        float fMaxFall = g_pWorldController->GetFloatGameSetting(GMST_fFallDamageDistanceMin);
        NiPoint3 kOffset(kDirection.x * fDistance, kDirection.y * fDistance, kDirection.z * fDistance);
        NiPoint3 kPlace(kPosition.x + kOffset.x, kPosition.y + kOffset.y, kPosition.z + kOffset.z);
        RaiseToEyes(kEyes, kPlace);
        if ((!g_pDataHandler->m_pCurrentInteriorCell && IsLandNear(kEyes, kPosition.z, fMaxFall))
            || HasFloor(pPick, kEyes, fMaxFall)) {
            pResult->x = kEyes.x;
            pResult->y = kEyes.y;
            pResult->z = kPosition.z;
            bFound = true;
        }
    }
    return bFound;
}
