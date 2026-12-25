// MobileActor: entering and leaving the simulation, and each step in it.
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/ai_behavior.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/animation_data.h>
#include <game/attack_state.h>
#include <game/data_handler.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/ni_matrix.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

static inline float GetDeltaTime() { return g_pWorldController->m_fDeltaTime; }

// Drops all but the first of the collisions with one reference. The corpses
// that still float or fall collide as well.
void MobileActor::GatherCollisions(float fDeltaTime) {   // 0x00522ae0
    if (IsActiveInline() && GetActorBit(5) && g_pWorldController->m_bCollisionEnabled
        && (m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD
            || m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_CORPSE_FLOATING_UP
            || m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_CORPSE_FALLING)) {
        MobileObject::GatherCollisions(fDeltaTime);
        if (!g_pWorldController->m_bCollisionEnabled) {
            m_uiActorFlags &= ~MOBILE_FLAG_GROUND_COLLISION;
            m_pCollidingReference = 0;
        }
        int iCount = m_ucCountCollisionResults;
        for (int i = 0; i < iCount - 1; i++) {
            Collision* pCollision = &m_pCollisions[i];
            if (pCollision->m_ucProcessingState == 0 && pCollision->m_bValid) {
                for (int j = i + 1; j < iCount; j++) {
                    if (m_pCollisions[j].m_ucProcessingState != 0
                        && pCollision->m_pColliderRef == m_pCollisions[j].m_pColliderRef) {
                        pCollision->m_bValid = false;
                        break;
                    }
                }
            }
        }
    } else {
        m_fCollisionDeltaTime = fDeltaTime;
        m_sUnknown24 = 0;
    }
}

static inline const NiPoint3& GetVelocity(NiNode* pNode) {
    if (pNode->m_pkVelocities) return *(const NiPoint3*)pNode->m_pkVelocities;
    return NiPoint3::ZERO;
}

// Applies what moves the actor besides its own walking, then lets the
// animation controller work out the rest. Scripts make an NPC sneak, run or
// jump with the four force flags.
void MobileActor::Physics8(float fDeltaTime) {   // 0x00523700
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD || !IsActiveInline()) return;
    if (GetActorBit(23)) {
        // The push, in the actor's own axes: x to the right, y forwards.
        NiPoint3 kPush;
        kPush = NiPoint3::ZERO;
        if (m_ucFreeCorners > ACTOR_CORNERS_MARK) m_ucFreeCorners -= ACTOR_CORNERS_MARK;
        switch (m_ucFreeCorners) {
        case ACTOR_CORNER_BACK_LEFT | ACTOR_CORNER_BACK_RIGHT:
            kPush.x = 0.0f; kPush.y = -1.0f; kPush.z = 0.0f;
            break;
        case 0:
        case ACTOR_CORNER_FRONT_LEFT | ACTOR_CORNER_FRONT_RIGHT:
        case ACTOR_CORNERS_ALL:
        case ACTOR_CORNERS_MARK:
            kPush.x = 0.0f; kPush.y = 1.0f; kPush.z = 0.0f;
            break;
        case ACTOR_CORNER_BACK_RIGHT | ACTOR_CORNER_FRONT_RIGHT:
            kPush.x = 1.0f; kPush.y = 0.0f; kPush.z = 0.0f;
            break;
        case ACTOR_CORNER_BACK_LEFT | ACTOR_CORNER_FRONT_LEFT:
            kPush.x = -1.0f; kPush.y = 0.0f; kPush.z = 0.0f;
            break;
        case ACTOR_CORNER_BACK_LEFT:
            kPush.x = -1.0f; kPush.y = -1.0f; kPush.z = 0.0f;
            break;
        case ACTOR_CORNER_BACK_RIGHT:
            kPush.x = 1.0f; kPush.y = -1.0f; kPush.z = 0.0f;
            break;
        case ACTOR_CORNER_FRONT_LEFT:
            kPush.x = -1.0f; kPush.y = 1.0f; kPush.z = 0.0f;
            break;
        case ACTOR_CORNER_FRONT_RIGHT:
            kPush.x = 1.0f; kPush.y = 1.0f; kPush.z = 0.0f;
            break;
        }
        kPush.x *= 64.0f;
        kPush.y *= 64.0f;
        kPush.z *= 64.0f;
        UpdateInstantVelocity(GetOrientation() * kPush);
        m_uiActorFlags &= ~MOBILE_FLAG_PUSHED_ASIDE;
    }
    // Standing on something that moves takes the actor along.
    if (GetActorBit(21) && m_pCollidingReference) UpdateInstantVelocity(GetVelocity(m_pCollidingReference->m_spSceneNode));
    if (m_pActorAnimationController) {
        if (m_cActorType == 1) {
            MobileNPC* pNPC = (MobileNPC*)this;
            if (pNPC->m_bFlagForceSneak) {
                m_usMovementFlags |= MOVEMENT_SNEAKING;
                if (GetMovementBit(9)) m_usMovementFlags = m_usMovementFlags & ~MOVEMENT_RUNNING | MOVEMENT_WALKING;
            } else if (pNPC->m_bFlagForceRun) {
                if (m_usMovementFlags & MOVEMENT_ANY_DIRECTION && !GetMovementBit(13))
                    m_usMovementFlags = m_usMovementFlags & ~MOVEMENT_WALKING | MOVEMENT_RUNNING;
            } else if (!GetMovementBit(13) && !GetMovementBit(12)
                       && (pNPC->m_bFlagForceJump
                           || (pNPC->m_bFlagForceMoveJump && m_usMovementFlags & MOVEMENT_ANY_DIRECTION))) {
                m_pActorAnimationController->m_iUnknown9C = 1;
            }
        }
        m_pActorAnimationController->VirtualSlot04(fDeltaTime);
    }
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) OnDeath();
}

static inline void ClearFlag(MobileActor* pActor, int iBit) { pActor->m_uiFlags374 &= ~(1 << iBit); }

// Whether the actor's own record says what its AI does.
static inline bool HasAIPackageConfig(MobileActor* pActor) {
    Actor* pRecord = 0;
    if (pActor->m_pReference) pRecord = (Actor*)pActor->m_pReference->m_pBaseObject;
    return pRecord && pRecord->IsActorInstance() && pRecord->GetAIPackageConfig();
}

// Entering gives the actor an animation controller, a planner and its AI
// packages. Leaving takes them away and forgets the fight it was in. The dead
// never enter, and are left in the last pose of the group they died in. None of
// this happens to the player.
void MobileActor::EnterLeaveSimulation(bool bEnter) {   // 0x00524960
    if (m_pReference && m_pReference->GetDisabled()) return;
    if (m_cActorType != 2) {
        if (bEnter && m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD) {
            CreateAnimationController();
            g_pWorldController->m_pMobManager->m_pProcessManager->AddPlanner(this);
            m_kActionData.m_kLastPositionBeforeCombat = *GetReferencePosition();
            if (!IsDyingOrDeadAnim()) {
                g_pWorldController->m_pMobManager->m_pProcessManager->SetupPackages(this);
                if (!IsActiveInline() && !g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) ActivateAbilities();
                m_sGreetDuration = 0;
                ClearFlag(this, 0);
                ResetScanTimer();
            }
        } else {
            if (g_pWorldController->m_pMagicInstanceController)
                g_pWorldController->m_pMagicInstanceController->RetireMagicCastByReference(m_pReference);
            if (m_pActorAnimationController) {
                delete m_pActorAnimationController;
                m_pActorAnimationController = 0;
            }
            if (m_pAIPlanner) {
                AIPackage* pPackage = m_pAIPlanner->GetActivePackage();
                if (pPackage && !HasAIPackageConfig(this)) {
                    if (pPackage->m_iPackageType != AI_PACKAGE_NONE) pPackage->Finalize();
                    m_pAIPlanner->RemovePackages(false);
                }
            }
            m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_UNDECIDED);
            if (m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD) {
                m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
                m_kActionData.m_ucAnimGroupCurrentAction = 0xFF;
                m_kActionData.SetAnimGroupBlocking(0xFF);
                m_uiActorFlags &= ~MOBILE_FLAG_SPELL_READIED;
                if (m_kActionData.m_pNockedProjectile) {
                    delete m_kActionData.m_pNockedProjectile;
                    m_kActionData.m_pNockedProjectile = 0;
                }
                SetActorFlags(MOBILE_FLAG_WEAPON_DRAWN, false);
                if (m_pReference && !g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) m_pReference->DetachWeaponNodes(true);
            }
            m_kActionData.m_fAttackSwing = 0.0f;
            m_kActionData.m_fSwingTimer = 0.0f;
            m_kActionData.m_fPhysicalDamage = 0.0f;
            m_kActionData.SetBlockingState(0);
            m_kActionData.SetAnimGroupStunEffect(0xFF);
            m_kActionData.SetPhysicalAttackType(0);
            if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) {
                AnimationData* pAnimation = m_pReference->GetAttachedAnimationData();
                if (pAnimation) {
                    unsigned char ucGroup = m_kActionData.m_ucAnimGroupCurrentAction;
                    pAnimation->m_fMovementSpeed = 1.0f;
                    pAnimation->PlayAnimationGroupForIndex(ucGroup, ANIM_PART_UPPER_BODY, 1, 0);
                    pAnimation->PlayAnimationGroupForIndex(ucGroup, ANIM_PART_LEFT_ARM, 1, 0);
                    pAnimation->PlayAnimationGroupForIndex(ucGroup, ANIM_PART_LOWER_BODY, 1, 0);
                    float fTiming = pAnimation->GetActionTiming(ucGroup, 1);
                    pAnimation->m_afTiming[ANIM_PART_UPPER_BODY] = fTiming;
                    pAnimation->m_afTiming[ANIM_PART_LOWER_BODY] = fTiming;
                    pAnimation->m_afTiming[ANIM_PART_LEFT_ARM] = fTiming;
                    pAnimation->Update(m_pReference, GetDeltaTime(), fTiming, 0, 1);
                }
                if (bEnter) bEnter = false;
            }
        }
    }
    MobileObject::EnterLeaveSimulation(bEnter);
}
