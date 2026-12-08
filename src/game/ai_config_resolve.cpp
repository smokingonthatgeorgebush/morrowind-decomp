// Replacing the names in a loaded AI package with the objects they name.
#include <float.h>
#include <stdlib.h>
#include <game/ai_config.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/npc.h>
#include <game/reference.h>
#include <game/util.h>

void ResolvePackage(void* pData, IteratedList::Node* pNode) {
    if (!pData) return;
    bool bFailed = false;
    switch (((AIPackageConfig*)pData)->m_iType) {
    case AI_CONFIG_ACTIVATE: {
        AIActivateConfig* pActivate = (AIActivateConfig*)pData;
        char* pcTargetID = pActivate->m_pcTargetID;
        pActivate->m_pTarget = g_pDataHandler->m_pNonDynamicData->ResolveObject(pcTargetID);
        if (!pActivate->m_pTarget) {
            bFailed = true;
            ReportWarning("Unable to locate target object '%s' in ActivatePack init.", pcTargetID);
        }
        free(pcTargetID);
        if (pActivate->m_pTarget) {
            pActivate->m_pTarget = g_pDataHandler->m_pNonDynamicData->FindReferenceInWorld(pActivate->m_pTarget);
            if (!pActivate->m_pTarget) {
                ReportWarning("Unable to locate target reference '%s' in ActivatePack init.", pcTargetID);
                bFailed = true;
            }
        }
        break;
    }
    case AI_CONFIG_FOLLOW: {
        AIFollowConfig* pFollow = (AIFollowConfig*)pData;
        char* pcTargetID = pFollow->m_pcTargetID;
        pFollow->m_pTarget = g_pDataHandler->m_pNonDynamicData->ResolveObject(pcTargetID);
        if (!pFollow->m_pTarget) {
            bFailed = true;
            ReportWarning("Unable to locate target '%s' in FollowPack init.", pcTargetID);
        }
        free(pcTargetID);
        char* pcCellName = pFollow->m_pcCellName;
        if (pcCellName) {
            pFollow->m_pCell = g_pDataHandler->m_pNonDynamicData->GetCellByName(pcCellName);
            if (!pFollow->m_pCell) ReportWarning("Unable to locate cell '%s' in FollowPack init.", pcCellName);
            free(pcCellName);
        } else if (pFollow->m_kDestination.z != FLT_MAX || pFollow->m_kDestination.y != FLT_MAX) {
            int iX = FloatToInt(pFollow->m_kDestination.x) >> 13;
            int iY = FloatToInt(pFollow->m_kDestination.y) >> 13;
            pFollow->m_pCell = g_pDataHandler->m_pNonDynamicData->GetCellByGrid(iX, iY);
            if (!pFollow->m_pCell) ReportWarning("Unable to locate cell (%i, %i) in FollowPack init.", iX, iY);
            if (pFollow->m_kDestination.z == FLT_MAX) {
                pFollow->m_kDestination.x = FLT_MAX;
                pFollow->m_kDestination.y = FLT_MAX;
            }
        }
        break;
    }
    case AI_CONFIG_ESCORT: {
        AIFollowConfig* pFollow = (AIFollowConfig*)pData;
        char* pcTargetID = pFollow->m_pcTargetID;
        pFollow->m_pTarget = g_pDataHandler->m_pNonDynamicData->ResolveObject(pcTargetID);
        if (!pFollow->m_pTarget) {
            bFailed = true;
            ReportWarning("Unable to locate target '%s' in EscortPack init.", pcTargetID);
        }
        free(pcTargetID);
        char* pcCellName = pFollow->m_pcCellName;
        if (pcCellName) {
            pFollow->m_pCell = g_pDataHandler->m_pNonDynamicData->GetCellByName(pcCellName);
            if (!pFollow->m_pCell) ReportWarning("Unable to locate cell '%s' in EscortPack init.", pcCellName);
            free(pcCellName);
        } else if (pFollow->m_kDestination.z != FLT_MAX || pFollow->m_kDestination.y != FLT_MAX) {
            int iX = FloatToInt(pFollow->m_kDestination.x) >> 13;
            int iY = FloatToInt(pFollow->m_kDestination.y) >> 13;
            pFollow->m_pCell = g_pDataHandler->m_pNonDynamicData->GetCellByGrid(iX, iY);
            if (!pFollow->m_pCell) ReportWarning("Unable to locate cell (%i, %i) in EscortPack init.", iX, iY);
            if (pFollow->m_kDestination.z == FLT_MAX) {
                pFollow->m_kDestination.x = FLT_MAX;
                pFollow->m_kDestination.y = FLT_MAX;
            }
        }
        break;
    }
    }
    if (bFailed && pNode) {
        delete pData;
        pNode->m_pData = 0;
    }
}
