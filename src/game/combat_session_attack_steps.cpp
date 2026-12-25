// CombatSession: fleeing, attacking and casting, one step at a time.
#include <float.h>
#include <game/actor_animation_controller.h>
#include <game/ai_position.h>
#include <game/anim_group.h>
#include <game/cell.h>
#include <game/combat_session.h>
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/vector3.h>
#include <game/world_controller.h>

// How long to wait before the next attack: the setting and up to 0.99 more, but
// no more than 0.9.
static inline void ChooseAttackDelay(CombatSession* pSession, MobileActor* pActor) {
    float fDelay;
    if (pActor->m_cActorType == 1) fDelay = g_pWorldController->GetFloatGameSetting(GMST_fCombatDelayNPC);
    else fDelay = g_pWorldController->GetFloatGameSetting(GMST_fCombatDelayCreature);
    float fChosen = TES3_Rand(0) % 100 * 0.01f + fDelay;
    pSession->m_fAttackDelay = fChosen;
    fDelay += 0.9f;
    if (fChosen > fDelay) pSession->m_fAttackDelay = fDelay;
}

// Runs to a random point of the path grid while the target can reach the actor,
// and stops once it cannot. With no way to run it faces the target and backs
// off.
int CombatSession::Flee(MobileActor* pActor) {   // 0x00549da0
    if (!pActor->TestFlag374(6)) pActor->PlayVoiceover(6);
    MobileActor* pTarget = pActor->m_kActionData.m_pTarget;
    float fDistance = GetDistanceToActorBounds(pActor, pTarget, true);
    float fCombatDistance = g_pWorldController->GetFloatGameSetting(GMST_fCombatDistance);
    if (pTarget->GetActorBit(10)) fCombatDistance *= g_pWorldController->GetFloatGameSetting(GMST_fCombatDistanceWerewolfMod) + 1.0f;
    float fReach = pTarget->GetAttackReach();
    if (fReach < fCombatDistance) fReach *= fCombatDistance;
    if (fReach >= 1000.0f) fReach = FLT_MAX;
    if (fDistance < fReach) {
        if (pActor->m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_FLEE) {
            Cell* pCell = pActor->GetCell();
            if (pCell) {
                PathGrid* pGrid = pCell->GetPathGrid();
                if (pGrid) {
                    IteratedList* pNodes = &pGrid->m_kNodes;
                    IteratedList::Node* pNode = pNodes->GetAt((unsigned int)TES3_Rand(0) % pNodes->GetCount());
                    NiPoint3 kPoint;
                    kPoint = ((PathGridNode*)pNode->GetData())->GetPosition();
                    if (kPoint.x != FLT_MAX) {
                        if (!g_pDataHandler->m_pCurrentInteriorCell) {
                            kPoint.x += pCell->GetExteriorGridX() << 13;
                            kPoint.y += pCell->GetExteriorGridY() << 13;
                        }
                        pActor->StartPathTo(kPoint);
                        if (pActor->m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE) return 1;
                    }
                }
            }
            pActor->TurnTowards(pTarget->GetReferencePosition(), 15.0f, true);
            pActor->m_usMovementFlags |= 0x201;
        }
    } else if (pActor->m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_FLEE) {
        pActor->StopFleeing(PATH_FAILURE_NONE);
    } else {
        pActor->ClearMovementFlags();
    }
    return 1;
}

// Starts an attack when the delay is over and the target within reach, and
// draws one that has started.
int CombatSession::Attack(MobileActor* pActor) {   // 0x0054a290
    if (!pActor->IsWeaponAnimNotCreatureAttack() || pActor->GetFlagWeaponDrawn()) {
        if (pActor->m_pReadiedWeapon && !pActor->m_pReadiedWeapon->m_pObject->GetSceneGraphNode()) return 0;
        float fRange = 0.0f;
        bool bInRange = IsInStrikingRange(pActor, pActor->m_kActionData.GetTarget(), &fRange, 0);
        if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_WAIT) pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
        if ((pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_IDLE
             || (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_READY
                 && (pActor->m_kActionData.m_ucAnimGroupCurrentAction < 0x13 || pActor->m_kActionData.m_ucAnimGroupCurrentAction > 0x1A)))
            && !pActor->m_kActionData.m_ucBlockingState) {
            m_fAttackTimer = g_pWorldController->m_fDeltaTime + m_fAttackTimer;
            if (!(m_fAttackTimer < m_fAttackDelay)) {
                ChooseAttackDelay(this, pActor);
                if (bInRange && !(m_fAttackTimer < m_fAttackDelay)) {
                    int iRoll = TES3_Rand(0) % 100;
                    switch (g_aiAnimGroupAttackKind[pActor->GetReadiedWeaponAnimationGroup()]) {
                    case ATTACK_KIND_CREATURE:
                        if (iRoll < 33) pActor->m_kActionData.m_ucPhysicalAttackType = 5;
                        else if (iRoll < 66) pActor->m_kActionData.m_ucPhysicalAttackType = 6;
                        else pActor->m_kActionData.m_ucPhysicalAttackType = 7;
                        break;
                    case ATTACK_KIND_PROJECTILE:
                        if (!pActor->GetMovementBit(11)) pActor->m_kActionData.m_ucPhysicalAttackType = 4;
                        break;
                    case ATTACK_KIND_MELEE:
                        pActor->m_kActionData.m_ucPhysicalAttackType = ChooseAttackDirection();
                        break;
                    }
                    float fSwing = TES3_Rand(0) % 100 * 0.01f + 0.1f;
                    if (fSwing > 1.0f) fSwing = 1.0f;
                    m_fAttackTimer = 0.0f;
                    pActor->GetAnimationController()->StartAttackAnimation(fSwing);
                }
            }
        } else if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_SWING_UP) {
            pActor->GetAnimationController()->UpdateAttackSwing(bInRange);
        }
        return 1;
    }
    return 0;
}

// Casts the readied spell when the delay is over and the target within reach.
int CombatSession::CastWithinReach(MobileActor* pActor) {   // 0x0054a500
    if (!pActor->GetFlagSpellReadied()) return 0;
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_WAIT) pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_IDLE && !pActor->m_kActionData.m_ucBlockingState) {
        MagicSourceCombo* pSource = &pActor->m_kCurrentSpell;
        if (pSource && pSource->m_pSpell) {
            m_fAttackTimer = g_pWorldController->m_fDeltaTime + m_fAttackTimer;
            if (!(m_fAttackTimer < m_fAttackDelay)) {
                ChooseAttackDelay(this, pActor);
                float fRange = 0.0f;
                if (IsInStrikingRange(pActor, pActor->m_kActionData.GetTarget(), &fRange, 0) && !(m_fAttackTimer < m_fAttackDelay)) {
                    m_fAttackTimer = 0.0f;
                    pActor->GetAnimationController()->StartCastAnimation();
                    g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(
                        pActor->m_pReference, &pActor->m_kCurrentEnchantedItem, pSource);
                    g_pWorldController->m_pMagicInstanceController->ProcessInstances(0.0f);
                }
            }
        }
    }
    return 1;
}

// The same from any distance.
int CombatSession::Cast(MobileActor* pActor) {   // 0x0054a670
    if (!pActor->GetFlagSpellReadied()) return 0;
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_WAIT) pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_IDLE && !pActor->m_kActionData.m_ucBlockingState) {
        MagicSourceCombo* pSource = &pActor->m_kCurrentSpell;
        if (pSource && pSource->m_pSpell) {
            m_fAttackTimer = g_pWorldController->m_fDeltaTime + m_fAttackTimer;
            if (!(m_fAttackTimer < m_fAttackDelay)) {
                ChooseAttackDelay(this, pActor);
                if (!(m_fAttackTimer < m_fAttackDelay)) {
                    m_fAttackTimer = 0.0f;
                    pActor->GetAnimationController()->StartCastAnimation();
                    g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(
                        pActor->m_pReference, &pActor->m_kCurrentEnchantedItem, pSource);
                }
            }
        }
    }
    return 1;
}
