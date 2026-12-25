// How fast a fighting actor moves just now.
#include <game/combat_session.h>

// The flying speed is worked out and then not used, as in the original.
static inline float CalculateCurrentSpeed(MobileActor* pActor) {
    bool bFlying = false;
    bool bSwimming = false;
    bool bRunning = false;
    if (pActor->GetPrevMovementBit(13)) bFlying = true;
    else if (pActor->GetPrevMovementBit(11)) bSwimming = true;
    if (pActor->GetPrevMovementBit(9)) bRunning = true;
    if (bFlying) pActor->CalculateFlySpeed();
    if (bSwimming) {
        if (bRunning) return pActor->CalculateSwimRunSpeed();
        return pActor->CalculateSwimSpeed();
    }
    if (bRunning) return pActor->CalculateRunSpeed();
    return pActor->CalculateWalkSpeed();
}

float GetCurrentMoveSpeed(MobileActor* pActor) {   // 0x00548d20
    if (!pActor) return 0.0f;
    return CalculateCurrentSpeed(pActor);
}
