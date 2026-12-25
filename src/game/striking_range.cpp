// Whether an actor's attack reaches another actor.
#include <game/combat_session.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

// Gives the distance between the two in *pfRange. A reach below
// fCombatDistance is a factor for it. The last parameter is not used.
bool IsInStrikingRange(MobileActor* pActor, MobileActor* pTarget, float* pfRange, int iUnknown) {   // 0x00554e50
    if (!pTarget || !pActor || !pTarget->IsActiveInline()) return false;
    *pfRange = GetDistanceToActorBounds(pActor, pTarget, true);
    float fReach = pActor->GetAttackReach();
    float fCombatDistance = g_pWorldController->GetFloatGameSetting(GMST_fCombatDistance);
    if (fReach < fCombatDistance) fReach = fCombatDistance * fReach;
    if (GetHeightDifference(pActor->GetReferencePosition(), pTarget->GetReferencePosition()) < fReach && *pfRange < fReach) return true;
    return false;
}
