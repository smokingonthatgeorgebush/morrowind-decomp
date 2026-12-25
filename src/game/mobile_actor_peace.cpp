// TES3::MobileActor: ending fights.
#include <game/ai_package.h>
#include <game/combat_session.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

void MobileActor::EndCombatWithPlayer() {
    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
    if (pPlayer) {
        pPlayer->StopAlliesFighting();
        pPlayer->m_uiActorFlags &= ~0x100000;
        IteratedList* pList = pPlayer->GetFriendlyActorList();
        IteratedList::Node* pCursor = pList->m_pCursor;
        for (IteratedList::Node* p = pList->GetFirst(); p; p = pList->GetNext()) {
            MobileActor* pFriend = (MobileActor*)p->m_pData;
            if (pFriend) {
                pFriend->ResetCombatState();
                pFriend->GetTargetActorList()->RemoveAll();
            }
        }
        pList->m_pCursor = pCursor;
    }
    IteratedList* pAll = g_pWorldController->m_pAllMobileActors;
    for (IteratedList::Node* p = pAll->GetFirst(); p; p = pAll->GetNext()) {
        MobileActor* pActor = (MobileActor*)p->m_pData;
        if (pActor->m_pReference && (pActor->GetActorBit(20) || pActor->m_kActionData.m_sFightAttrCombatChange)) {
            pActor->StopAlliesFighting();
            pActor->GetTargetActorList()->RemoveAll();
            pActor->ResetCombatState();
        }
    }
}

static inline void SetAnimStateAttack(ActionData& kData, int iState) { kData.m_ucAnimStateAttack = iState; }
static inline int GetUnknown224(MobileActor* pActor) { return pActor->m_cUnknown224; }

// The first actor in the list that is in the simulation and not disabled;
// the list's cursor is left where it was.
static inline MobileActor* FindActiveActor(IteratedList* pList) {
    IteratedList::Node* pSavedCursor = pList->m_pCursor;
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
        MobileActor* pActor = (MobileActor*)pNode->m_pData;
        if (!pActor) continue;
        bool bActive = (pActor->m_uiActorFlags >> 2) & 1;
        if (bActive && pActor->m_pReference && pActor->m_pReference->GetDisabled()) continue;
        if (bActive) {
            pList->m_pCursor = pSavedCursor;
            return pActor;
        }
    }
    pList->m_pCursor = pSavedCursor;
    return 0;
}

// NOT MATCHING YET (0x00558720): 2 bytes short. Ours keeps a zero in ebx
// from the start (for bForce = false and the zero arguments), which pushes
// the search's active flag into a stack byte: the early-return "is active"
// spill family, a dead end this cycle. The original only zeroes ebx for the
// deletes, and compares the friend's +0x224 as an int. Tried: if, ternary and
// comparison forms of the reused argument, a target-clearing helper, a
// reference setter for the attack state, and an inline friend search.
// Leaves combat; with bForce false, an actor that finds a new target keeps
// fighting. The argument is reused: past the target search it is "not the
// player", which also decides whether the equipped constant effects go.
bool MobileActor::StopCombat(bool bForce) {
    if (!bForce && PickNewTarget()) return false;
    bForce = false;
    if (m_cActorType != 2) bForce = true;
    if (!IsDyingOrDeadAnim() && bForce) {
        if (GetFlagWeaponDrawn()) SetAnimStateAttack(m_kActionData, ATTACK_STATE_UNREADYING_WEAPON);
        if (GetFlagSpellReadied()) SetAnimStateAttack(m_kActionData, ATTACK_STATE_UNREADYING_MAGIC);
    }
    m_kActionData.SetTarget(0, 0);
    m_kActionData.SetHitTarget(0, 0);
    MobileActor* pFriend = FindActiveActor(GetFriendlyActorList());
    if (!pFriend || GetUnknown224(pFriend) != 2) m_cUnknown224 = -1;
    GetTargetActorList()->RemoveAll();
    if (m_pPursuit) {
        delete m_pPursuit;
        m_pPursuit = 0;
    }
    if (m_pUnknown1BC) {
        delete m_pUnknown1BC;
        m_pUnknown1BC = 0;
    }
    if (m_pCombatSession) {
        delete (CombatSession*)m_pCombatSession;
        m_pCombatSession = 0;
    }
    if (bForce) {
        RemoveEquippedConstantEffectEnchs();
        m_cFriendlyFireHitCount = 0;
    }
    m_uiActorFlags &= ~0x10000;
    if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FLOATING_UP && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FALLING) m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    if (!IsDyingOrDeadAnim() && !m_cUnknownC0) m_cUnknownC0 = 1;
    return true;
}
