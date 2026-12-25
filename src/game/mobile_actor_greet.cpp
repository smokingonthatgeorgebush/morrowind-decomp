// TES3::MobileActor: noticing the player, and what follows.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/global_variable.h>
#include <game/iterated_list.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

float __cdecl GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70
// In combat: within striking range and nothing in between. Otherwise within a
// distance (0: 128), in the same cell and in sight. Working name.
bool CanReachActor(MobileActor* pActor, MobileActor* pTarget, float fDistance);   // 0x0053b830

// 100 when the player has come close enough to say hello to. Bit 0 of the flags
// remembers that this was done, until the player is twice as far away. An actor
// with a hello rating of 0 never greets, nor one that follows, escorts or
// activates.
float MobileActor::GetGreetRating(MobileActor* pTarget) {   // 0x00530df0
    if (m_cActorType && pTarget == g_pWorldController->GetMobilePlayer() && !m_cReturnStage && !pTarget->GetFlagInCombat()
        && pTarget->IsNotKnockedDownOrOut() && m_sGreetDuration == 0
        && !pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY]
        && pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON] < 75) {
        float fHello = (float)m_iHello;
        if (fHello == 0.0f) return fHello;
        AIPackage* pPackage = m_pAIPlanner->GetActivePackage();
        if (!pPackage || pPackage->m_iPackageType < AI_PACKAGE_ESCORT || pPackage->m_iPackageType > AI_PACKAGE_ACTIVATE) {
            NiPoint3 kTarget = *pTarget->GetReferencePosition();
            NiPoint3 kPosition = *GetReferencePosition();
            float fDistance = GetDistance(&kPosition, &kTarget);
            fHello = (float)g_pWorldController->GetGameSettingValue(GMST_iGreetDistanceMultiplier) * fHello;
            if (TestFlag374(0) && fHello + fHello < fDistance) {
                ClearFlag374(0);
                m_kActionData.m_pTarget = 0;
            }
            if (!TestFlag374(0) && fHello > fDistance) {
                if (pTarget) {
                    m_kActionData.m_pTarget = pTarget;
                    return 100.0f;
                }
                m_kActionData.m_pTarget = 0;
                return 100.0f;
            }
        }
    }
    return 0.0f;
}

// Confronts the player about the bounty: walks up and talks, or goes after the
// player. With the bounty gone it lets it be.
void MobileActor::UpdateAlarmed() {   // 0x00531a00
    if (GetBaseSlot164()) {
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        if (pPlayer->m_bBountySuspended && pPlayer->GetBounty() > 0
            && g_pWorldController->m_pGvarCharGenState->m_fValue == -1.0f) {
            AlertAlliesAgainst(this, pPlayer);
            return;
        }
        if (pPlayer->GetBounty() == 0) {
            pPlayer->m_bBountySuspended = true;
            EndCombatWithPlayer();
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
            return;
        }
        if (GetMovementBit(12)) return;
        if (!pPlayer) return;
        m_kTurnTarget = *pPlayer->GetReferencePosition();
        if (CanReachActor(this, pPlayer, 128.0f)) {
            if (TurnTowards(pPlayer->GetReferencePosition(), 15.0f, false) && !pPlayer->m_bBountySuspended) {
                if (pPlayer->GetBounty() >= 1 && !pPlayer->GetFlagWerewolf()) {
                    pPlayer->m_uiActorFlags |= 0x100000;
                    g_pWorldController->ProcessGlobalScripts();
                    StartDialogue();
                }
                pPlayer->m_bBountySuspended = true;
            }
            return;
        }
        if (IsValidCombatTarget(pPlayer, 1)) {
            StartPursuit(pPlayer, true);
            return;
        }
    }
    m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_ATTACK;
}

// Keeps away from the closest fighter within 640 units, the player included.
// With none, or once it has got away, it goes back to what it was doing.
void MobileActor::UpdateAvoid() {   // 0x00531f20
    float fClosest = 640.0f;
    MobileActor* pClosest = 0;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    NiPoint3 kPosition = *GetReferencePosition();
    float fPlayer = GetDistance(&kPosition, pPlayer->GetReferencePosition());
    if (pPlayer->GetFlagInCombat() && fPlayer <= 640.0f) {
        fClosest = fPlayer;
        pClosest = pPlayer;
    }
    ProcessManager* pProcessManager = g_pWorldController->m_pMobManager->m_pProcessManager;
    pProcessManager->Lock("ActorState::Avoid");
    IteratedList* pPlanners = &pProcessManager->m_kAIPlanners;
    IteratedList::Node* pCursor = pPlanners->m_pCursor;
    for (IteratedList::Node* p = pPlanners->GetFirst(); p; p = pPlanners->GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)p->m_pData;
        if (pPlanner) {
            MobileActor* pActor = pPlanner->m_pMobileActor;
            if (pActor && pActor != this && pActor->GetFlagInCombat()) {
                float fDistance = GetDistance(&kPosition, pActor->GetReferencePosition());
                if (fDistance <= fClosest) {
                    fClosest = fDistance;
                    pClosest = pActor;
                }
            }
        }
    }
    pPlanners->m_pCursor = pCursor;
    pProcessManager->Unlock();
    if (pClosest && !WalkTo(&m_kActionData.m_kWalkDestination) && CanReachActor(this, pClosest, 0.0f)) {
        TurnTowards(pClosest->GetReferencePosition(), 15.0f, true);
        m_usMovementFlags = m_usMovementFlags & 0xFDFF | 0x101;   // walk, not run
        return;
    }
    ClearMovementFlags();
    if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
    m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    m_cReturnStage = COMBAT_RETURN_START;
}
