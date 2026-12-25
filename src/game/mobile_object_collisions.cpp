// MobileObject: looking for what the next step runs into.
#include <game/actor_animation_controller.h>
#include <game/ai_behavior.h>
#include <game/attack_state.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

class MobCollisionGroup {
public:
    void FindCollisions(float fDeltaTime);     // 0x006fd740
};

static inline bool IsActive(const MobileObject* pMobile) {
    if (IsInSimulation(pMobile) && pMobile->m_pReference && pMobile->m_pReference->GetDisabled()) return false;
    return IsInSimulation(pMobile);
}

// An actor that stands still and does nothing can't run into anything.
// m_ucUnknown98 is the animation group it plays.
static inline bool NeedsCollisions(MobileActor* pActor) {
    return pActor->GetAnimationController()->m_ucUnknown98 > 0x11
        || (pActor->IsDyingOrDeadAnim() && pActor->m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD)
        || pActor->m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_CORPSE_FLOATING_UP
        || pActor->IsAttackingOrCasting()
        || pActor->m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_ATTACK
        || pActor->GetMovementBit(12) || pActor->GetMovementBit(14)   // jumping, falling
        || pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_KNOCKED_DOWN
        || pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_KNOCKED_OUT
        || pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DYING
        || g_pWorldController->m_ucForcedCollisions > 0;
}

// The last IsActor() has no effect, as in the original.
void MobileObject::GatherCollisions(float fDeltaTime) {   // 0x00560ee0
    m_fCollisionDeltaTime = fDeltaTime;
    m_sUnknown24 = 0;
    if (IsActive(this) && GetActorBit(5) && g_pWorldController->m_bCollisionEnabled && m_pCollisionGroup) {
        if ((GetActorBit(3) && m_usMovementFlags > MOVEMENT_ANY_DIRECTION)
            || (IsActor() && NeedsCollisions((MobileActor*)this))) {
            m_pReference->m_spSceneNode->Update(0.0f, false, false);
            CollideWithTerrain(m_fCollisionDeltaTime);
            ((MobCollisionGroup*)m_pCollisionGroup)->FindCollisions(m_fCollisionDeltaTime);
        } else {
            IsActor();
        }
    }
}
