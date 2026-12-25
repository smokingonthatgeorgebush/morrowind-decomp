// MobileActor: whether an actor gets to do anything.
#include <game/actor.h>
#include <game/ai_behavior.h>
#include <game/attack_state.h>
#include <game/mobile_active.h>
#include <game/ui.h>
#include <game/world_controller.h>

// A bit of MenuController::m_uiGameplayFlags: while it is set, actors only
// stand and wait. Working name.
enum { GAMEPLAY_ACTORS_WAIT = 0x8 };

static inline Actor* GetActorObject(MobileActor* pActor) { return (Actor*)pActor->m_pReference->m_pBaseObject; }

// A corpse that falls or floats up still moves. For the player this is only
// used when flag 15 is not set.
void MobileActor::UpdateBehavior() {   // 0x00521ce0
    if (m_cActorType == 2 && GetActorBit(15)) return;
    if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FLOATING_UP &&
        m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FALLING && IsDyingOrDeadAnim()) {
        return;
    }
    if (!IsActiveInline()) return;
    if (!GetActorObject(this)->CanSwim() && !GetActorObject(this)->CanWalk() && !GetActorObject(this)->CanFly()) return;
    if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_ACTORS_WAIT) {
        m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_WAIT;
        ClearMovementFlags();
        if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
    } else {
        ProcessCrimes();
        PerformBehavior();
    }
}
