// MobileActor: the actor object behind it, and bringing it back to life.
#include <game/actor.h>
#include <game/ai_planner.h>
#include <game/cell.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

Actor* MobileActor::GetActorBase() {
    if (!m_pReference) return 0;
    return (Actor*)m_pReference->m_pBaseObject;
}

// Standing, no action, no current animation group.
static inline void ResetActionStates(ActionData& kData) {
    kData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
    kData.m_cAIBehaviorState = AI_BEHAVIOR_HELLO;
    kData.m_ucAnimGroupCurrentAction = 0xFF;
}

void MobileActor::Resurrect(bool bResetPosition) {
    if (!IsDyingOrDeadAnim()) return;
    ResetActionStates(m_kActionData);
    m_uiActorFlags &= ~0x6000;
    m_usMovementFlags = 0;
    switch ((unsigned char)m_cActorType) {
    case 2:
        m_pAIPlanner->AssignMobileActor(this);
        m_kHealth.SetCurrentToBase();
        m_kMagicka.SetCurrentToBase();
        m_kFatigue.SetCurrentToBase();
        m_kMagickaMultiplier.SetCurrentToBase();
        if (m_kHealth.GetCurrent() <= 0.0f) m_kHealth.ModBaseAndCurrentCapped(100.0f, true, true);
        g_pWorldController->GetMobilePlayer()->SetBounty(0);
        SetupCollision();
        EnterLeaveSimulation(true);
        break;
    default: {
        Actor* pActor = (Actor*)m_pReference->m_pBaseObject;
        Inventory* pInventory = &pActor->m_kInventory;
        pActor->UnequipAllItems(this);
        pInventory->RemoveAll();
        pInventory->CopyFrom(&pActor->GetBaseActor()->m_kInventory);
        pInventory->ResolveLeveledLists(this);
        pActor->ReevaluateEquipment();
        m_pReference->SetDeleted(false);
        if (bResetPosition) {
            Reference* pReference = m_pReference;
            pReference->m_kPosition = pReference->GetAttachedPosition();
            pReference = m_pReference;
            pReference->m_kOrientation = pReference->GetAttachedOrientation();
        }
        Cell* pCell = m_pReference->GetCell();
        if (pCell) {
            m_pReference->ResetVisualNode(false);
            NiNode* pNode = m_pReference->GetSceneGraphNode();
            if (pNode) {
                NiNode* pRoot = pCell->GetOrCreatePickObjectsRoot();
                pRoot->AttachChild(pNode, true);
                pNode->UpdateProperties();
                pNode->UpdateEffects();
                pRoot->Update(0.0f, false, true);
            }
        }
        g_pWorldController->m_pMobManager->AddMob(m_pReference);
        m_uiActorFlags &= ~0x4000000;
        SetReference(m_pReference);
        break;
    }
    }
    if (!m_kListFriendlyActors.Contains(this)) m_kListFriendlyActors.AddTail(this);
    HandleMovementCollision(true);
}
