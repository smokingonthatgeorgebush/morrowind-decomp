// TES3::AIPackage: where wandering, escorting and following actors go next.
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/animation_data.h>
#include <game/combat_session.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/world_controller.h>

static inline Object* GetBaseObject(Reference* pReference) { return pReference->m_pBaseObject; }

// With no distance to wander the actor only plays idles. For a while after
// running into a door it just runs on.
void AIPackageWander::ChooseDestination() {   // 0x00533f10
    if (m_pOwningActor->m_fUnknownC4 > 0.0f) {
        Collision kCollision = m_pOwningActor->GetLastCollision();
        if (kCollision.m_pColliderRef
            && GetBaseObject(kCollision.m_pColliderRef)->m_kObjectType.Get() == OBJECT_TYPE_DOOR) {
            m_pOwningActor->m_usMovementFlags |= 0x201;
            return;
        }
    }
    if (!m_iDistance) {
        if (!m_bIdling) m_pOwningActor->ClearMovementFlags();
        ChooseIdle();
        m_bMoving = false;
        return;
    }
    if (m_pPath && m_pPath->m_kPoints.size()) {
        m_pOwningActor->GetAnimationController()->StopTurning();
        m_pOwningActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
        m_kTargetPosition = GetFirstPoint(m_pPath->m_kPoints);
        m_pPath->m_kPoints.pop_front();
        m_bMoving = true;
        return;
    }
    ChooseIdle();
    if (!m_bIdling) ChooseWanderTarget();
}

// Rolls for each of the eight idles; the highest roll below its idle's chance
// wins.
void AIPackageWander::ChooseIdle() {   // 0x00533be0
    if (m_bMoving) return;
    if (m_bIdling && (unsigned char)m_pOwningActor->GetAnimationAttachment()->m_acCurrentAnimGroup[0] < 1) m_bIdling = false;
    if (m_pOwningActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_IDLE) m_bIdling = false;
    if (m_bIdling) return;
    int iBestRoll = 0;
    int iBestIdle = 0;
    for (int i = 1; i <= 8; i++) {
        int iRoll = TES3_Rand(0) % 100;
        int iChance = m_aIdles[i - 1].m_iChance;
        if ((int)(g_pWorldController->GetFloatGameSetting(GMST_fIdleChanceMultiplier) * iChance) > iRoll && iBestRoll < iRoll) {
            iBestRoll = iRoll;
            iBestIdle = i;
        }
    }
    if (iBestRoll) {
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_IDLE;
        m_pOwningActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_WAIT;
        m_pOwningActor->GetAnimationController()->PlayIdle(iBestIdle, true);
        m_bIdling = true;
    } else {
        if (m_pOwningActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_WAIT) {
            m_pOwningActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
        }
        m_pOwningActor->GetAnimationController()->StopTurning();
        m_bIdling = false;
    }
}

// NOT MATCHING YET (0x00535250): 8 bytes. The original saves edi one
// instruction later, which rotates eax and edx for the rest of the block. Tried
// early return and nesting, setters for each store, the path in a local and
// other ways to take the first point off (about 1300 variants).
void AIPackageEscort::ChooseDestination() {
    if (m_bMoving) return;
    if (m_pPath) {
        if (m_pPath->m_kPoints.size()) {
            m_kTargetPosition = GetFirstPoint(m_pPath->m_kPoints);
            m_pPath->m_kPoints.pop_front();
            m_pOwningActor->m_kActionData.m_kWalkDestination = m_kTargetPosition;
            m_bMoving = true;
            m_cUnknown04 = 1;
        }
    } else {
        m_kTargetPosition = m_kStayPoint;
        m_pOwningActor->m_kActionData.m_kWalkDestination = m_kTargetPosition;
        m_bMoving = true;
        m_cUnknown04 = 0;
    }
}

static inline float GetFarthest(AIPackageFollow* pPackage) { return pPackage->m_fDistance + 128.0f; }

// The points the other actor went through, or that actor itself when it is too
// far away.
void AIPackageFollow::ChooseDestination() {   // 0x00535a20
    if (m_bMoving) return;
    if (m_kPoints.size()) {
        m_kTargetPosition = GetFirstPoint(m_kPoints);
        m_kPoints.pop_front();
        m_pOwningActor->m_kActionData.m_kWalkDestination = m_kTargetPosition;
        m_bMoving = true;
    } else {
        float fDistance;
        if (!m_pOwningActor->GetMovementBit(13) && !m_pOwningActor->GetMovementBit(11)
            && !m_pTargetActor->GetMovementBit(13) && !m_pTargetActor->GetMovementBit(11)) {
            fDistance = GetDistanceToActorBounds(m_pOwningActor, m_pTargetActor, 1);
        } else {   // one of them is flying or swimming
            fDistance = GetDistanceToActorBounds(m_pOwningActor, m_pTargetActor, 0);
        }
        if (fDistance > GetFarthest(this)) {
            m_pOwningActor->m_kActionData.m_kWalkDestination = *m_pTargetActor->GetReferencePosition();
            m_kTargetPosition = m_pOwningActor->m_kActionData.m_kWalkDestination;
            m_bMoving = true;
        }
    }
}
