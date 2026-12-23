// Clearing an actor out of the other actors' target lists.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

void DataHandler::RemoveFromAllTargetLists(MobileActor* pActor) {
    for (unsigned int i = 0; i < g_uiInteriorCellBufferSize + g_uiExteriorCellBufferSize; i++) {
        Cell* pCell = i < g_uiInteriorCellBufferSize ? m_ppInteriorCellBuffer[i]
                                                    : m_ppExteriorCellBuffer[i - g_uiInteriorCellBufferSize];
        if (!pCell) continue;
        ReferenceList* pList = &pCell->m_kActors;
        if (!pList) continue;
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile || !pMobile->IsActor()) continue;
            IteratedList* pTargets = pMobile->GetTargetActorList();
            if (!pTargets) continue;
            for (IteratedList::Node* pNode = pTargets->GetFirst(); pNode; pNode = pTargets->GetNext()) {
                if (pNode->m_pData == pActor
                    && (pActor->m_cActorType != 2 || !g_pWorldController->GetMobilePlayer()->IsKnownWerewolf())) {
                    pTargets->RemoveNode(pNode);
                }
            }
        }
    }
}
