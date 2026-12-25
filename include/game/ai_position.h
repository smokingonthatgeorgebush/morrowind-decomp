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
// Sets up the pick that looks for the floor under an actor.
void InitFloorPick();                                                // 0x0053ad30
// Whether the actor has some way of travelling to the point, by swimming, flying or walking.
bool CanTravelTo(MobileActor* pActor, const NiPoint3* pPoint);       // 0x0053b620: working name
bool IsBadPosition(const NiPoint3* pFrom, const NiPoint3* pPoint);   // 0x0053ba20
Cell* GetExteriorCellAt(const NiPoint3* pPoint);                     // 0x0053c2a0
// Whether the actor could still travel to where its velocity takes it.
bool CanTravelOn(MobileActor* pActor);                               // 0x0053b700
struct Vector3;
// The point, or the origin for a null pointer.
Vector3 GetPointOrOrigin(const NiPoint3* pPoint);                    // 0x0053af40
// Casts a ray at the references around a point; whether it hit any. Working name.
bool PickNearbyReferences(struct NiPick* pPick, Vector3 kOrigin, Vector3 kDirection, float fDistance);   // 0x0053baa0
// Looking for path grid points; FLT_MAX in x for none.
Vector3 FindClosestPathPoint(MobileActor* pActor, const NiPoint3* pPoint);         // 0x0053be60
Vector3 FindClosestPathPointInCell(MobileActor* pActor, const NiPoint3* pPoint);   // 0x0053bc20
Vector3 FindPathPointInCell(Cell* pFrom, Cell* pCell, const NiPoint3* pPoint);     // 0x0053bfe0
bool IsPathPoint(MobileActor* pActor, const NiPoint3* pPoint);                     // 0x0053c140

#endif // GAME_AI_POSITION_H
