// MobileActor: what an actor does in a frame.
#include <game/ai_planner.h>
#include <game/combat_session.h>
#include <game/game_setting_ids.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

static inline void StandStill(MobileActor* pActor) {
    if (!pActor->GetActorBit(9)) pActor->SetInstantVelocity(NiPoint3::ZERO);
}

static inline void SetFlag(MobileActor* pActor, unsigned int uiMask, bool bSet) {
    if (bSet) pActor->m_uiActorFlags |= uiMask;
    else pActor->m_uiActorFlags &= ~uiMask;
}

static inline void SetAnimState(ActionData& kData, int iState) { kData.m_ucAnimStateAttack = iState; }

// Looks for targets every now and then, counts down a greeting, does a step of
// the current behaviour, and leaves the rest to the AI package.
void MobileActor::PerformBehavior() {   // 0x0052eaa0
    m_usPrevMovementFlags = m_usMovementFlags;
    ClearMovementFlags();
    if (m_pAIPlanner) {
        if (!IsDyingOrDeadAnim()) {
            m_fScanTimer += g_pWorldController->m_fDeltaTime;
            if (m_fScanTimer >= m_fScanInterval + 1.0f) {
                m_fScanTimer = 0.0f;
                ScanForTargets();
                UpdateCarriedLight();
            }
            SurfaceForAir();
        }
        if (!m_cReturnStage) {
            float fGreetDuration = m_sGreetDuration;
            if (fGreetDuration != 0.0f) {
                if (m_fGreetTimer == 0.0f) m_fGreetTimer = g_pWorldController->GetDeltaTime();
                else m_fGreetTimer += g_pWorldController->GetDeltaTime();
                if (fGreetDuration <= m_fGreetTimer) {
                    m_fGreetTimer = 0.0f;
                    m_sGreetDuration = 0;
                }
            }
        }
    }
    switch (m_kActionData.m_cAIBehaviorState) {
    case AI_BEHAVIOR_HELLO:
        if (m_sGreetDuration > 0) {
            NiPoint3 kPlayer = *g_pWorldController->GetMobilePlayer()->GetReferencePosition();
            float fDistance = GetPointDistance(GetReferencePosition(), &kPlayer);
            if (g_pWorldController->GetFloatGameSetting(GMST_fGreetDistanceReset) < fDistance) {
                m_sGreetDuration = 0;
            } else if (KeepFacing(&kPlayer, 45.0f)) {
                GetAnimationController()->PlayIdle(1, true);
                m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_WAIT;
            } else {
                m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
            }
        } else {
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        }
        break;
    case AI_BEHAVIOR_WAIT:
        m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_WAIT;
        break;
    case AI_BEHAVIOR_GREET:
        if (!IsDyingOrDeadAnim()) {
            if (PlayVoiceover(0)) {
                m_sGreetDuration = g_pWorldController->GetGameSettingValue(GMST_iGreetDuration);
                m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_HELLO;
            } else {
                m_uiFlags374 |= 1;
                m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
            }
        }
        break;
    case AI_BEHAVIOR_13: {   // walks up to the player to talk
        NiPoint3 kPlayer = *g_pWorldController->GetMobilePlayer()->GetReferencePosition();
        // The dialogue starts one frame, and the flag is cleared the next.
        if (TurnTowards(&kPlayer, 15.0f, false)) {
            SetAnimState(m_kActionData, ATTACK_STATE_WAIT);
            if (!GetActorBit(24)) {
                g_pWorldController->ProcessGlobalScripts();
                StartDialogue();
            }
            SetFlag(this, 0x1000000, !GetActorBit(24));
        }
        break;
    }
    case AI_BEHAVIOR_CORPSE_FLOATING_UP:
        UpdateCorpseFloatingUp();
        break;
    case AI_BEHAVIOR_CORPSE_FALLING:
        if (IsDyingOrDeadAnim() || m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] > 0) {
            StandStill(this);
            float fDeltaTime = g_pWorldController->m_fDeltaTime;
            NiPoint3 kFall;
            UpdateConstantVelocity(((NiPoint3*)g_pWorldController->m_pMobManager->m_afGravity)->Multiply(kFall, fDeltaTime));
            if ((GetActorBit(21) && m_pReference) || IsUnderwater(64.0f)) {
                if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) {
                    g_pWorldController->m_pMobManager->RemoveMob(m_pReference);
                    m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
                }
            }
        } else {
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        }
        break;
    case AI_BEHAVIOR_ATTACK:
        UpdateCombat();
        break;
    case AI_BEHAVIOR_PURSUE:
        if (m_pPursuit && !m_pPursuit->IsFinished()) m_pPursuit->Update();
        else StopPursuit();
        break;
    case AI_BEHAVIOR_FLEE:
        if (GetActorBit(16) && m_pCombatSession && m_pCombatSession->m_iSelectedAction == COMBAT_ACTION_FLEE) {
            MobileActor* pTarget = m_kActionData.m_pTarget;
            if (pTarget) {
                float fDistance = GetPointDistance(GetReferencePosition(), pTarget->GetReferencePosition());
                if (g_pWorldController->GetFloatGameSetting(GMST_fFleeDistance) < fDistance) {
                    float fTargetHeight = pTarget->m_fHeight;
                    float fHeight = m_fHeight;
                    if (!CanSee(GetReferencePosition(), fHeight, pTarget->GetReferencePosition(), fTargetHeight)) {   // got away
                        StandStill(this);
                        ClearMovementFlags();
                        m_pCombatSession->SelectAction(COMBAT_ACTION_UNDECIDED);
                        StopFleeing(PATH_FAILURE_NONE);
                        return;
                    }
                }
            }
        }
        if (m_pPath) m_pPath->Follow();
        else m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        break;
    case AI_BEHAVIOR_AVOID:
        UpdateAvoid();
        break;
    case AI_BEHAVIOR_WALK:
        m_cPrevAIBehaviourState = m_kActionData.m_cAIBehaviorState;
        if (GetPrevMovementBit(9)) m_usMovementFlags |= 0x200;
        else m_usMovementFlags |= 0x100;
        m_usMovementFlags |= 1;
        TurnToFace(&m_kActionData.m_kWalkDestination);
        break;
    case AI_BEHAVIOR_FORCED_CAST:
        UpdateForcedCast();
        break;
    case AI_BEHAVIOR_ALARMED:
        if (TurnTowards(g_pWorldController->GetMobilePlayer()->GetReferencePosition(), 15.0f, false)) UpdateAlarmed();
        break;
    case AI_BEHAVIOR_11:
        TurnToPoint(&m_kActionData.m_kWalkDestination);
        break;
    }
    ReturnFromCombat();
    if (!m_cReturnStage && m_pAIPlanner && (m_pAIPlanner->GetPackageCount() || m_pAIPlanner->m_pCurrentPackageConfig)) {
        m_pAIPlanner->UpdatePackages();
    }
}
