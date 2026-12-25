// TES3::ProcessManager: making AI packages from their configuration.
#include <game/ai_config.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/animation_data.h>
#include <game/mob_manager.h>
#include <game/mobile.h>

// Adds the package a record or a script asks for to the actor's.
void ProcessManager::AddConfiguredPackage(void* pConfig, MobileActor* pActor) {   // 0x0056ebf0
    switch (((AIPackageConfig*)pConfig)->m_iType) {
    case AI_CONFIG_TRAVEL: {
        AITravelConfig* pTravelConfig = (AITravelConfig*)pConfig;
        AIPackageTravel* pTravel = new AIPackageTravel(pTravelConfig->m_kDestination.x, pTravelConfig->m_kDestination.y, pTravelConfig->m_kDestination.z);
        pTravel->SetOwningActor(pActor);
        pTravel->m_bReset = pTravelConfig->m_bReset;
        pActor->m_pAIPlanner->AddPackageAtEnd(pTravel);
        break;
    }
    case AI_CONFIG_WANDER: {
        AIWanderConfig* pWanderConfig = (AIWanderConfig*)pConfig;
        AIPackageWander* pWander = new AIPackageWander;
        int iDistance = (unsigned short)pWanderConfig->m_sDistance;
        if (iDistance) pWander->m_iDistance = iDistance;
        else pWander->m_iDistance = 0;
        pWander->m_usDuration = pWanderConfig->m_ucDuration;
        unsigned short usHour = (signed char)pWanderConfig->m_ucTimeOfDay;
        if (usHour) pWander->m_iHourOfDay = usHour;
        pWander->m_bReset = pWanderConfig->m_bReset;
        pWander->SetOwningActor(pActor);
        AnimationData* pAnimation = pActor->GetAnimationAttachment();
        const unsigned char* pucChance;
        unsigned char ucIdle;
        for (ucIdle = 1, pucChance = pWanderConfig->m_aucIdles; ucIdle <= 8; ucIdle++, pucChance++) {
            if (pAnimation && pAnimation->HasAnimGroupLayer(ucIdle)) pWander->SetIdleChance(ucIdle, *pucChance);
            else pWander->SetIdleChance(ucIdle, 0);
        }
        pActor->m_pAIPlanner->AddPackageAtEnd(pWander);
        break;
    }
    case AI_CONFIG_ESCORT: {
        AIFollowConfig* pEscortConfig = (AIFollowConfig*)pConfig;
        AIPackageEscort* pEscort = new AIPackageEscort;
        pEscort->m_usDuration = pEscortConfig->m_ucDuration;
        ((AIPackageFollow*)pEscort)->SetStayPoint(&pEscortConfig->m_kDestination);
        pEscort->SetStartPosition(&pEscortConfig->m_kDestination);
        ((AIPackageFollow*)pEscort)->SetDestinationCell(pEscortConfig->m_pCell);
        pEscort->SetOwningActor(pActor);
        pEscort->SetTargetFromObject((PhysicalObject*)pEscortConfig->m_pTarget);
        pEscort->m_bReset = pEscortConfig->m_bReset;
        pActor->m_pAIPlanner->AddPackageAtEnd(pEscort);
        break;
    }
    case AI_CONFIG_FOLLOW: {
        AIFollowConfig* pFollowConfig = (AIFollowConfig*)pConfig;
        AIPackageFollow* pFollow = new AIPackageFollow;
        pFollow->m_usDuration = pFollowConfig->m_ucDuration;
        pFollow->SetStayPoint(&pFollowConfig->m_kDestination);
        pFollow->SetStartPosition(&pFollowConfig->m_kDestination);
        if (pFollowConfig->m_pCell) pFollow->SetDestinationCell(pFollowConfig->m_pCell);
        pFollow->SetOwningActor(pActor);
        pFollow->SetTargetFromObjectIfActive((PhysicalObject*)pFollowConfig->m_pTarget);
        pFollow->m_bReset = pFollowConfig->m_bReset;
        pActor->m_pAIPlanner->AddPackageAtEnd(pFollow);
        break;
    }
    case AI_CONFIG_ACTIVATE: {
        AIActivateConfig* pActivateConfig = (AIActivateConfig*)pConfig;
        AIPackageActivate* pActivate = new AIPackageActivate;
        pActivate->SetOwningActor(pActor);
        pActivate->SetTargetReference((Reference*)pActivateConfig->m_pTarget);
        pActivate->m_bReset = pActivateConfig->m_bReset;
        pActor->m_pAIPlanner->AddPackageAtEnd(pActivate);
        break;
    }
    }
}
