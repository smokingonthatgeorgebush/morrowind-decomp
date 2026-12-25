// TES3::MobileActor: ending fights.
#include <game/ai_package.h>
#include <game/combat_session.h>
#include <game/iterated_list.h>
#include <game/mobile_active.h>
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
        if (pActor && pActor->IsActiveInline()) {
            pList->m_pCursor = pSavedCursor;
            return pActor;
        }
    }
    pList->m_pCursor = pSavedCursor;
    return 0;
}

// NOT MATCHING YET (0x00558720): 3 bytes long. The original zeroes ebx for the
// three deletes (cmp edi,ebx; mov [esi+1B8h],ebx), ours writes the zeros out;
// and the friend search's two exits are laid out in another order. Tried: a
// single exit from the search, the friend's +0x224 in a local or returned by a
// helper, nested tests, and clearing the combat flag with SetActorFlags.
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
    if (m_pPath) {
        delete m_pPath;
        m_pPath = 0;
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
