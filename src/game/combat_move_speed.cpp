// How fast a fighting actor moves just now.
#include <game/combat_session.h>

// NOT MATCHING YET (0x00548d20): the original pushes ebx only after the null
// check (139 bytes against 138); reordering the three flags did not move it.
// The flying speed is worked out and then not used, as in the original.
float GetCurrentMoveSpeed(MobileActor* pActor) {
    if (!pActor) return 0.0f;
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
