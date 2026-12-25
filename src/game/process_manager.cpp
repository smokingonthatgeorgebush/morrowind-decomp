// TES3::ProcessManager: setup and the actors it simulates.
#include <game/actor.h>
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <game/object_type.h>
#include <ni/NiPoint3.h>

float GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70

void ProcessManager::SetAIDistanceScale(float fScale) {
    m_fAIDistance = fScale * 6000.0f + 1000.0f;
}

ProcessManager::ProcessManager() {
    m_kPlannerQueue.m_iCount = 0;
    m_kPlannerQueue.m_pHead = 0;
    m_kPlannerQueue.m_pTail = 0;
    m_kPlannerQueue.m_pFree = 0;
    m_kPlannerQueue.m_pBlocks = 0;
    m_kPlannerQueue.m_uiBlockSize = 2;
    m_pMobilePlayer = 0;
    m_fAIDistance = 2000.0f;
    if (g_pWorldController) SetAIDistanceScale(g_pWorldController->m_fAIDistanceScale);
    m_iActivePlannerCount = 0;
}

void ProcessManager::DeletePlayer() {
    if (m_pMobilePlayer) {
        delete m_pMobilePlayer;
        m_pMobilePlayer = 0;
    }
}

// A dead actor's corpse is timestamped as it leaves.
void ProcessManager::ForgetActor(Reference* pReference) {
    if (pReference) {
        MobileActor* pActor = (MobileActor*)pReference->GetAttachedMobileObject();
        if (pActor) {
            Object* pBase = pReference->m_pBaseObject;
            switch (pBase->m_kObjectType.Get()) {
            case OBJECT_TYPE_CREATURE:
            case OBJECT_TYPE_NPC:
                if (pActor->m_cActorType != 2) {
                    pActor->SetCorpseHourstamp(g_pWorldController->m_pGvarDaysPassed->m_fValue * 24.0f
                        + g_pWorldController->m_pGvarGameHour->m_fValue);
                }
                AIPlanner* pPlanner = pActor->m_pAIPlanner;
                if (pPlanner) {
                    pPlanner->EnterLeaveSimulation(false);
                    pPlanner->RemoveMobileActor(pActor);
                }
                break;
            }
        }
    }
}

// The loaded save's player is reused when there is one.
void ProcessManager::CreatePlayer() {
    NonDynamicData* pNonDynamicData = g_pDataHandler->m_pNonDynamicData;
    Reference* pReference = pNonDynamicData->m_pPlayerSaveGame;
    if (pReference && pReference->GetAttachedMobileObject()) {
        m_pMobilePlayer = (MobilePlayer*)pReference->GetAttachedMobileObject();
        m_pMobilePlayer->Initialize(pReference->m_pBaseObject);
    } else {
        m_pMobilePlayer = new MobilePlayer();
        m_pMobilePlayer->Initialize(0);
    }
    if (!m_pMobilePlayer->m_pAIPlanner) {
        m_pMobilePlayer->m_pAIPlanner = new AIPlanner();
        m_pMobilePlayer->m_pAIPlanner->AssignMobileActor(m_pMobilePlayer);
    }
}

void ProcessManager::AddPlanner(MobileActor* pActor) {
    if (!pActor->m_pAIPlanner) {
        pActor->m_pAIPlanner = new AIPlanner();
        pActor->m_pAIPlanner->AssignMobileActor(pActor);
    } else {
        pActor->SetupCollision();
    }
    AIPlanner* pPlanner = pActor->m_pAIPlanner;
    if (pPlanner && pPlanner->m_iRefCount > 0) {
        m_kCriticalSection.Enter("ProcessManager::AddPlanner");
        if (!m_kAIPlanners.FindData(pPlanner)) {
            m_kAIPlanners.AddTail(pPlanner);
            if (m_iActivePlannerCount < 500) m_apActivePlanners[m_iActivePlannerCount++] = pPlanner;
        }
        m_kCriticalSection.Leave();
    }
}

bool ProcessManager::IsWithinRange(MobileActor* pActor, MobileActor* pTarget, float fRange) {
    if (pActor && pActor != pTarget) {
        if (!g_pDataHandler->m_pCurrentInteriorCell || pTarget->GetCell() == pActor->GetCell()) {
            if (GetDistance(pTarget->GetReferencePosition(), pActor->GetReferencePosition()) <= fRange) return true;
        }
    }
    return false;
}

// An actor with no packages yet takes them from its record.
void ProcessManager::SetupPackages(MobileActor* pActor) {
    if (!(short)pActor->m_pAIPlanner->m_iNextOpenPackageIndex) {
        Actor* pBase = pActor->GetActorBase();
        if (pBase->GetAIPackageConfig()) {
            pActor->m_pAIPlanner->m_pCurrentPackageConfig = pBase->GetAIPackageConfig();
        } else {
            IteratedList* pConfigs = (IteratedList*)pActor->m_pReference->m_pBaseObject->GetAIConfigsList();
            if (pConfigs) {
                for (IteratedList::Node* p = pConfigs->GetFirst(); p; p = pConfigs->GetNext()) {
                    AddConfiguredPackage(p->m_pData, pActor);
                }
                if (pActor->m_kActionData.m_sCountAIPackages == -1) pActor->m_kActionData.m_sCountAIPackages = 0;
            }
        }
    }
    pActor->m_pAIPlanner->m_iCurrentPackageIndex = pActor->m_kActionData.m_sCountAIPackages;
}
