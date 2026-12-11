// Whether an actor can get to a place by any means it has.
#include <game/actor.h>
#include <game/ai_position.h>
#include <game/mobile.h>
#include <game/reference.h>

static inline Actor* BaseActorOf(MobileActor* pMobile) {
    return (Actor*)pMobile->m_pReference->m_pBaseObject;
}

bool CanTravelTo(MobileActor* pActor, const NiPoint3* pPoint) {
    if (pActor->IsPureSwimmer() && pActor->CanStandAt(pPoint)) return true;
    if ((pActor->IsPureFlyer() || pActor->GetMovementBit(13)) && pActor->CanFlyAt(pPoint)) return true;
    if (!pActor->IsPureSwimmer() && pActor->GetMovementBit(11) && BaseActorOf(pActor)->CanSwim()) return true;
    if (!pActor->IsPureFlyer() && pActor->GetMovementBit(13) && BaseActorOf(pActor)->CanFly()) return true;
    if (BaseActorOf(pActor)->CanWalk() && pActor->CanWalkAt(pPoint)) return true;
    return false;
}
