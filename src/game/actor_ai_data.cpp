// The AI package config carried by NPC and creature instances. The setters are
// here because the instance destructors call them.
#include <game/creature.h>
#include <game/ai_planner.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/reference.h>

// Starts with the package type. Working name.
struct AIPackageData {
    int m_iType;
};

static inline void FreeAIData(void* pData) {
    AIPackageData* p = (AIPackageData*)pData;
    switch (p->m_iType) {
    case 1:
        delete p;
        break;
    case 2:
        delete p;
        break;
    case 3:
        delete p;
        break;
    case 4:
        delete p;
        break;
    case 5:
        delete p;
        break;
    default:
        delete p;
        break;
    }
}

void NPCInstance::SetAIData(void* pData, Reference* pReference) {
    if (m_pAIData == pData) return;
    if (m_pAIData) FreeAIData(m_pAIData);
    m_pAIData = pData;
    if (pReference) {
        MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
        if (pMobile && pMobile->IsActor() && pMobile->m_pAIPlanner) {
            pMobile->m_pAIPlanner->m_pCurrentPackageConfig = pData;
            if (pData) {
                switch (((AIPackageData*)pData)->m_iType) {
                case 1:
                case 3:
                case 4:
                    pMobile->m_sGreetDuration = 0;
                    break;
                case 2: {
                    Reference* pMobileReference = pMobile->m_pReference;
                    pMobileReference->m_kPosition = *pMobile->GetReferencePosition();
                    break;
                }
                }
            }
        }
    }
}

void CreatureInstance::SetAIData(void* pData, Reference* pReference) {
    if (m_pAIData == pData) return;
    if (m_pAIData) FreeAIData(m_pAIData);
    m_pAIData = pData;
    if (pReference) {
        MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
        if (pMobile && pMobile->IsActor() && pMobile->m_pAIPlanner) {
            pMobile->m_pAIPlanner->m_pCurrentPackageConfig = pData;
        }
    }
}

void NPCInstance::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pAIData) {
        StandaloneNode kNode(0);
        kNode.m_pData = m_pAIData;
        ResolvePackage(m_pAIData, &kNode);
        if (!kNode.m_pData) {
            ReportWarning("Error initializing AI Pack on clone '%s'.", GetObjectID());
            m_pAIData = 0;
        }
    }
}

void CreatureInstance::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pAIData) {
        StandaloneNode kNode(0);
        kNode.m_pData = m_pAIData;
        ResolvePackage(m_pAIData, &kNode);
        if (!kNode.m_pData) {
            ReportWarning("Error initializing AI Pack on clone '%s'.", GetObjectID());
            m_pAIData = 0;
        }
    }
}
