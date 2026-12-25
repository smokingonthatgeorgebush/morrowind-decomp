// Where to put something next to an actor. Working names.
#ifndef GAME_MOBILE_PLACE_H
#define GAME_MOBILE_PLACE_H

class MobileObject;
class NiPoint3;
class PhysicalObject;
class Reference;

// A free place for the object at that distance from the mobile, or the
// mobile's own position. iDirection is the side to try first (0 to 3); with 5
// it goes on from the last side used. Returns pResult.
NiPoint3* GetPlacePositionNear(NiPoint3* pResult, MobileObject* pMobile, PhysicalObject* pObject, float fDistance,
                               int iDirection);   // 0x0045d490
// The same beside a reference.
NiPoint3* GetPlacePosition(NiPoint3* pResult, Reference* pReference, PhysicalObject* pObject, float fDistance,
                           int iDirection);   // 0x0045d960
NiPoint3* GetPlacePositionNearPlayer(NiPoint3* pResult, PhysicalObject* pObject, float fDistance, int iDirection);   // 0x0045d460

#endif // GAME_MOBILE_PLACE_H
