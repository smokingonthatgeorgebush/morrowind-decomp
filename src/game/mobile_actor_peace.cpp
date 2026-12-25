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

static inline void ClearFlags(unsigned int& uiFlags, unsigned int uiMask) { uiFlags &= ~uiMask; }

// The +0x224 state of the first actor in the list that is in the simulation
// and not disabled, or -1; the list's cursor is left where it was.
static inline int GetFirstActiveState(IteratedList* pList) {
    IteratedList::Node* pSavedCursor = pList->m_pCursor;
    IteratedList::Node* pNode = pList->GetFirst();
    if (pNode) {
        do {
            MobileActor* pActor = (MobileActor*)pNode->m_pData;
            if (pActor && pActor->IsActiveInline()) {
                pList->m_pCursor = pSavedCursor;
                return pActor->m_cUnknown224;
            }
            pNode = pList->GetNext();
        } while (pNode);
    }
    pList->m_pCursor = pSavedCursor;
    return -1;
}

// Leaves combat; with bForce false, an actor that finds a new target keeps
// fighting. The argument is reused: past the target search it is "not the
// player", which also decides whether the equipped constant effects go.
bool MobileActor::StopCombat(bool bForce) {   // 0x00558720
    if (!bForce && PickNewTarget()) return false;
    bForce = false;
    if (m_cActorType != 2) bForce = true;
    if (!IsDyingOrDeadAnim() && bForce) {
        if (GetFlagWeaponDrawn()) SetAnimStateAttack(m_kActionData, ATTACK_STATE_UNREADYING_WEAPON);
        if (GetFlagSpellReadied()) SetAnimStateAttack(m_kActionData, ATTACK_STATE_UNREADYING_MAGIC);
    }
    m_kActionData.SetTarget(0, 0);
    m_kActionData.SetHitTarget(0, 0);
    if (GetFirstActiveState(GetFriendlyActorList()) != 2) m_cUnknown224 = -1;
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
        delete m_pCombatSession;
        m_pCombatSession = 0;
    }
    if (bForce) {
        RemoveEquippedConstantEffectEnchs();
        m_cFriendlyFireHitCount = 0;
    }
    ClearFlags(m_uiActorFlags, 0x10000);
    if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FLOATING_UP && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FALLING) m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    if (!IsDyingOrDeadAnim() && !m_cUnknownC0) m_cUnknownC0 = 1;
    return true;
}
