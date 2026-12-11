// MobileCollisionHandler: an actor running into an object.
#include <game/mobile.h>

bool MobileCollisionHandler::ActorHitObjectFalling(MobileObject* pMobile, Collision* pCollision) {
    bool bResult = ObjectFalling(pMobile, pCollision, false);
    FUN_00551af0(pMobile, pCollision);
    return bResult;
}

bool MobileCollisionHandler::ActorHitObject2000(MobileObject* pMobile, Collision* pCollision) {
    bool bResult = Object2000(pMobile, pCollision, false);
    FUN_00551af0(pMobile, pCollision);
    return bResult;
}
