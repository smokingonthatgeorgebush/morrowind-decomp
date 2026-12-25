// MobileActor: one step of a fight.
#include <game/combat_session.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

static inline void StandStill(MobileActor* pActor) {
    if (!pActor->GetActorBit(9)) pActor->SetInstantVelocity(NiPoint3::ZERO);
    pActor->ClearMovementFlags();
}

static inline bool CanSeeTarget(MobileActor* pActor, const NiPoint3* pFrom, MobileActor* pTarget, const NiPoint3* pTo) {
    float fTargetHeight = pTarget->m_fHeight;
    float fHeight = pActor->m_fHeight;
    return CanSee(pFrom, fHeight, pTo, fTargetHeight);
}

// Shots leave below the eyes and go for the feet.
static inline bool CanShootAtTarget(MobileActor* pActor, const NiPoint3* pFrom, MobileActor* pTarget, const NiPoint3* pTo) {
    float fTargetHeight = pTarget->m_fHeight;
    float fHeight = pActor->m_fHeight;
    return CanSee(pFrom, fHeight * 0.7f, pTo, fTargetHeight * 0.05f);
}

// Picks a target and an action, and carries the action out as far as possible
// this frame. Without a way to see the target the actor pursues it instead.
void MobileActor::UpdateCombat() {   // 0x00559120
    if (!GetActorBit(16)) {
        m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        return;
    }
    if (!IsNotKnockedDownOrOut() || m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] > 0) return;
    if (IsDyingOrDeadAnim()) {
        StopCombat(true);
        return;
    }
    if (!m_pCombatSession->PickNearestTarget(this)) {
        if (m_pCombatSession->RetargetPlayer(this)) {
            m_pCombatSession->SelectAction(COMBAT_ACTION_FLEE);
        } else {
            ClearMovementFlags();
            if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
            StopCombat(true);
            return;
        }
    }
    m_pCombatSession->RecheckAction();
    if (!m_pCombatSession->m_iSelectedAction || g_pWorldController->m_pMobManager->m_pProcessManager->m_bThreeSecondsPassed) {
        m_pCombatSession->DetermineNextAction();
    }
    int iAction = m_pCombatSession->m_iSelectedAction;
    MobileActor* pTarget = m_kActionData.m_pTarget;
    NiPoint3 kTarget = *pTarget->GetReferencePosition();
    NiPoint3 kPosition = *GetReferencePosition();
    bool bCanSee;
    if (iAction == COMBAT_ACTION_CAST_ON_TARGET || iAction == COMBAT_ACTION_MARKSMAN) {
        bCanSee = CanShootAtTarget(this, &kPosition, pTarget, &kTarget);
    } else {
        bCanSee = CanSeeTarget(this, &kPosition, pTarget, &kTarget);
    }
    if (bCanSee) {
        float fDistance = GetPointDistance(&kPosition, &kTarget);
        if (GetPointDistance(&kPosition, &m_kTurnTarget) > fDistance) m_kTurnTarget = kTarget;
        switch (iAction) {
        case COMBAT_ACTION_USE_POTION:
            m_pCombatSession->CheckVerticalReach(this);
            m_pCombatSession->Aim(this);
            m_pCombatSession->DrinkPotion(this);
            break;
        case COMBAT_ACTION_USE_ENCHANTED_ITEM:
            m_pCombatSession->CheckVerticalReach(this);
            m_pCombatSession->Aim(this);
            if (m_pCombatSession->ReadyMagic(this) && m_pCombatSession->DrinkPotion(this)) m_pCombatSession->Cast(this);
            break;
        case COMBAT_ACTION_CAST_ON_SELF:
            m_pCombatSession->CheckVerticalReach(this);
            m_pCombatSession->Aim(this);
            if (m_pCombatSession->ReadyMagic(this)) m_pCombatSession->Cast(this);
            m_pCombatSession->Dodge(this);
            break;
        case COMBAT_ACTION_SUMMON:
            m_pCombatSession->CheckVerticalReach(this);
            m_pCombatSession->Aim(this);
            if (fDistance > 1024.0f) {
                m_pCombatSession->Approach(this);
            } else {
                if (m_pCombatSession->ReadyMagic(this)) m_pCombatSession->Cast(this);
            }
            m_pCombatSession->Dodge(this);
            break;
        case COMBAT_ACTION_CAST_ON_TARGET:
            m_pCombatSession->CheckVerticalReach(this);
            if (m_pCombatSession->Aim(this)) {
                if (m_pCombatSession->ReadyMagic(this)) m_pCombatSession->CastWithinReach(this);
                m_pCombatSession->HoldRange(this);
                m_pCombatSession->Dodge(this);
            }
            break;
        case COMBAT_ACTION_CAST_ON_TOUCH:
            m_pCombatSession->CheckVerticalReach(this);
            if (m_pCombatSession->Aim(this)) {
                if (m_pCombatSession->ReadyMagic(this)) m_pCombatSession->CastWithinReach(this);
                m_pCombatSession->Approach(this);
                m_pCombatSession->Dodge(this);
            }
            break;
        case COMBAT_ACTION_MARKSMAN:
            m_pCombatSession->CheckVerticalReach(this);
            if (m_pCombatSession->Aim(this)) {
                if (m_pCombatSession->ReadyWeapon(this)) m_pCombatSession->Attack(this);
                m_pCombatSession->HoldRange(this);
                m_pCombatSession->Dodge(this);
            }
            break;
        case COMBAT_ACTION_MELEE:
            m_pCombatSession->CheckVerticalReach(this);
            if (m_pCombatSession->Aim(this)) {
                if (m_pCombatSession->ReadyWeapon(this)) m_pCombatSession->Attack(this);
                m_pCombatSession->Approach(this);
                m_pCombatSession->Dodge(this);
            }
            break;
        case COMBAT_ACTION_HAND_TO_HAND:
            m_pCombatSession->CheckVerticalReach(this);
            if (m_pCombatSession->Aim(this)) {
                if ((!m_pReadiedWeapon || m_pCombatSession->PutAwayWeaponAndShield(this)) && m_pCombatSession->ReadyFists(this)) {
                    m_pCombatSession->Attack(this);
                }
                m_pCombatSession->Approach(this);
                m_pCombatSession->Dodge(this);
            }
            break;
        case COMBAT_ACTION_FLEE:
            if (GetFlagSpellReadied()) m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_UNREADYING_MAGIC;
            m_pCombatSession->Flee(this);
            break;
        }
    } else {
        if (iAction != COMBAT_ACTION_FLEE && iAction != COMBAT_ACTION_SUMMON) {
            m_pCombatSession->m_bUnknown04 = false;
            StartPursuit(pTarget, true);
            return;
        }
        StandStill(this);
    }
    if (m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE) return;
    if (GetMovementBit(0) || GetMovementBit(13) || GetMovementBit(11)) {
        // Meant to be the way it moves, but it is the position that is scaled.
        NiPoint3 kStep = *GetReferencePosition();
        float fFrameTime = g_pWorldController->m_fDeltaTime;
        ActorAnimationController* pController = GetAnimationController();
        float fMultiplier = pController->m_fSpeedMultiplier;
        float fLength = pController->CalculateMovementSpeed() * fMultiplier * fFrameTime;
        kStep.x *= fLength;
        kStep.y *= fLength;
        kStep.z *= fLength;
        if (kStep.x * kStep.x + kStep.y * kStep.y + kStep.z * kStep.z > 1.0f && WalkTo(&kStep)) {
            StandStill(this);
            m_kActionData.SetTarget(0, 0);
        }
    }
}
