// Questions the AI asks about places: water, size and distance. Working names.
#ifndef GAME_AI_POSITION_H
#define GAME_AI_POSITION_H

class Cell;
class MobileActor;
class MobileObject;
class NiPoint3;

// How long the actor's model is, front to back.
float GetModelDepth(MobileObject* pMobile);                          // 0x0053b440
bool IsUnderWaterLevel(const NiPoint3* pPoint);                      // 0x0053b4a0
bool IsAboveWaterSurface(MobileActor* pActor);                       // 0x0053b4c0
// How deep the water is at a point; 0 where there is none.
float GetWaterDepthAt(const NiPoint3* pPoint);                       // 0x0053b500
// Whether the water there covers more than three quarters of the actor.
bool IsSwimmingDepthAt(MobileActor* pActor, const NiPoint3* pPoint); // 0x0053b580
// Whether the actor has some way of travelling to the point, by swimming, flying or walking.
bool CanTravelTo(MobileActor* pActor, const NiPoint3* pPoint);       // 0x0053b620: working name
bool IsBadPosition(const NiPoint3* pFrom, const NiPoint3* pPoint);   // 0x0053ba20
Cell* GetExteriorCellAt(const NiPoint3* pPoint);                     // 0x0053c2a0

#endif // GAME_AI_POSITION_H
