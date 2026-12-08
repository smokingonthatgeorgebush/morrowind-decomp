// Freeing an actor record's travel destinations and AI packages.
#include <stdlib.h>
#include <game/ai_config.h>
#include <game/cell.h>
#include <game/iterated_list.h>
#include <game/reference.h>

void FreeTravelDestinations(IteratedList* pDestinations, bool bRemoveFromCell) {
    if (pDestinations) {
        while (pDestinations->m_uiCount) {
            IteratedList::Node* pNode = pDestinations->GetFirst();
            TravelDestination* pDestination = (TravelDestination*)pNode->m_pData;
            if (pDestination) {
                if (bRemoveFromCell) {
                    if (pDestination->m_pCell) pDestination->m_pCell->m_kPersistentRefs.Remove(pDestination->m_pMarker);
                    if (pDestination->m_pMarker) delete pDestination->m_pMarker;
                }
                if (pDestination->m_pcCellName) {
                    free(pDestination->m_pcCellName);
                    pDestination->m_pcCellName = 0;
                }
                delete pDestination;
            }
            pDestinations->RemoveNode(pNode);
        }
    }
}

void ClearAIPackageList(IteratedList* pList, bool bShared) {
    if (pList) {
        while (pList->m_uiCount) {
            IteratedList::Node* pNode = pList->GetFirst();
            AIPackageConfig* pPackage = (AIPackageConfig*)pNode->m_pData;
            switch (pPackage->m_iType) {
            case AI_CONFIG_TRAVEL:
                delete pPackage;
                break;
            case AI_CONFIG_WANDER:
                delete pPackage;
                break;
            case AI_CONFIG_ESCORT:
                if (!bShared) {
                    free(((AIFollowConfig*)pPackage)->m_pcTargetID);
                    free(((AIFollowConfig*)pPackage)->m_pcCellName);
                }
                delete pPackage;
                break;
            case AI_CONFIG_FOLLOW:
                if (!bShared) {
                    free(((AIFollowConfig*)pPackage)->m_pcTargetID);
                    free(((AIFollowConfig*)pPackage)->m_pcCellName);
                }
                delete pPackage;
                break;
            case AI_CONFIG_ACTIVATE:
                if (!bShared) free(((AIActivateConfig*)pPackage)->m_pcTargetID);
                delete pPackage;
                break;
            }
            pList->RemoveNode(pNode);
        }
    }
}
