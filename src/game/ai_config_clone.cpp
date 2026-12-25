// Copying an actor record's travel destinations and AI packages.
#include <stdlib.h>
#include <string.h>
#include <game/ai_config.h>
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/reference.h>
#include <game/activator.h>

// A heap copy of a string, or none.
static inline void CopyString(char*& pcCopy, const char* pcString) {
    if (pcString) {
        pcCopy = (char*)malloc(strlen(pcString) + 1);
        strcpy(pcCopy, pcString);
    } else {
        pcCopy = 0;
    }
}

IteratedList* CloneTravelDestinations(void* pActor, IteratedList* pFrom) {
    if (!pActor || !pFrom) return 0;
    g_pcAnimGroupListName = "Copy Travel Teleport List";
    IteratedList* pList = new IteratedList;
    for (IteratedList::Node* pNode = pFrom->GetFirst(); pNode; pNode = pFrom->GetNext()) {
        TravelDestination* pDestination = (TravelDestination*)pNode->m_pData;
        bool bLoading = g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters
            || g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading;
        if (pDestination && (pDestination->m_pCell || bLoading)) {
            ReferencePlacement* pPlacement = pDestination->m_pMarker->GetPlacement();
            if (pPlacement) {
                TravelDestination* pCopy = CreateTravelDestination(pDestination->m_pCell, &pPlacement->m_kPosition,
                                                                   &pPlacement->m_kOrientation);
                if (pDestination->m_pcCellName) {
                    pCopy->m_pcCellName = (char*)malloc(strlen(pDestination->m_pcCellName) + 1);
                    strcpy(pCopy->m_pcCellName, pDestination->m_pcCellName);
                }
                pList->AddTail(pCopy);
            }
        }
    }
    return pList;
}

IteratedList* CloneAIPackageList(IteratedList* pFrom, bool bShared) {
    if (!pFrom) return 0;
    g_pcAnimGroupListName = "Copy AI Pack List";
    IteratedList* pList = new IteratedList;
    for (IteratedList::Node* pNode = pFrom->GetFirst(); pNode; pNode = pFrom->GetNext()) {
        switch (((AIPackageConfig*)pNode->m_pData)->m_iType) {
            case AI_CONFIG_TRAVEL: {
                AITravelConfig* pCopy = new AITravelConfig;
                pCopy->m_iType = AI_CONFIG_TRAVEL;
                pCopy->m_kDestination = ((AITravelConfig*)pNode->m_pData)->m_kDestination;
                pCopy->m_bReset = true;
                pList->AddTail(pCopy);
                break;
            }
            case AI_CONFIG_WANDER: {
                AIWanderConfig* pCopy = new AIWanderConfig;
                pCopy->m_iType = AI_CONFIG_WANDER;
                pCopy->m_sDistance = ((AIWanderConfig*)pNode->m_pData)->m_sDistance;
                pCopy->m_ucDuration = ((AIWanderConfig*)pNode->m_pData)->m_ucDuration;
                pCopy->m_ucTimeOfDay = ((AIWanderConfig*)pNode->m_pData)->m_ucTimeOfDay;
                pCopy->m_bReset = true;
                for (int i = 0; i < 8; i++) pCopy->m_aucIdles[i] = ((AIWanderConfig*)pNode->m_pData)->m_aucIdles[i];
                pList->AddTail(pCopy);
                break;
            }
            case AI_CONFIG_ESCORT: {
                AIFollowConfig* pCopy = new AIFollowConfig;
                pCopy->m_iType = AI_CONFIG_ESCORT;
                pCopy->m_kDestination = ((AIFollowConfig*)pNode->m_pData)->m_kDestination;
                pCopy->m_ucDuration = ((AIFollowConfig*)pNode->m_pData)->m_ucDuration;
                pCopy->m_bReset = true;
                if (bShared) {
                    pCopy->m_pcTargetID = ((AIFollowConfig*)pNode->m_pData)->m_pcTargetID;
                    pCopy->m_pcCellName = ((AIFollowConfig*)pNode->m_pData)->m_pcCellName;
                } else {
                    CopyString(pCopy->m_pcTargetID, ((AIFollowConfig*)pNode->m_pData)->m_pcTargetID);
                    CopyString(pCopy->m_pcCellName, ((AIFollowConfig*)pNode->m_pData)->m_pcCellName);
                }
                pList->AddTail(pCopy);
                break;
            }
            case AI_CONFIG_FOLLOW: {
                AIFollowConfig* pCopy = new AIFollowConfig;
                pCopy->m_iType = AI_CONFIG_FOLLOW;
                pCopy->m_kDestination = ((AIFollowConfig*)pNode->m_pData)->m_kDestination;
                pCopy->m_ucDuration = ((AIFollowConfig*)pNode->m_pData)->m_ucDuration;
                pCopy->m_bReset = true;
                if (bShared) {
                    pCopy->m_pcTargetID = ((AIFollowConfig*)pNode->m_pData)->m_pcTargetID;
                    pCopy->m_pcCellName = ((AIFollowConfig*)pNode->m_pData)->m_pcCellName;
                } else {
                    CopyString(pCopy->m_pcTargetID, ((AIFollowConfig*)pNode->m_pData)->m_pcTargetID);
                    CopyString(pCopy->m_pcCellName, ((AIFollowConfig*)pNode->m_pData)->m_pcCellName);
                }
                pList->AddTail(pCopy);
                break;
            }
            case AI_CONFIG_ACTIVATE: {
                AIActivateConfig* pCopy = new AIActivateConfig;
                pCopy->m_iType = AI_CONFIG_ACTIVATE;
                pCopy->m_bReset = true;
                if (bShared) {
                    pCopy->m_pcTargetID = ((AIActivateConfig*)pNode->m_pData)->m_pcTargetID;
                } else {
                    CopyString(pCopy->m_pcTargetID, ((AIActivateConfig*)pNode->m_pData)->m_pcTargetID);
                }
                pList->AddTail(pCopy);
                break;
            }
        }
    }
    return pList;
}
