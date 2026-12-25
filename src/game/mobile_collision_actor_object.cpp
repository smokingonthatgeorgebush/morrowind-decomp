// CollisionResolver: an actor running into an object.
#include <game/mobile.h>

bool CollisionResolver::ActorHitObjectFalling(MobileObject* pMobile, Collision* pCollision) {
    bool bResult = ObjectFalling(pMobile, pCollision, false);
    PropTransferVelocity(pMobile, pCollision);
    return bResult;
}

bool CollisionResolver::ActorHitObject2000(MobileObject* pMobile, Collision* pCollision) {
    bool bResult = Object2000(pMobile, pCollision, false);
    PropTransferVelocity(pMobile, pCollision);
    return bResult;
}
