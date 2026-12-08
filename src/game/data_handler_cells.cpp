// DataHandler: which cells are loaded, their mobiles and lighting.
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/reference.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x00484af0): the original keeps a separate epilogue for
// each return of the grid test and saves ebx and ebp only in the exterior
// branch; VC6 merges ours.
bool DataHandler::IsCellInMemory(Cell* pCell, bool bCurrentOnly) {
    if (pCell) {
        if (!pCell->IsInterior()) {
            int iY = pCell->GetExteriorGridY();
            int iX = pCell->GetExteriorGridX();
            if (bCurrentOnly) {
                if (m_pCurrentInteriorCell) return false;
            } else {
                for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
                    if (m_ppExteriorCellBuffer[i] && m_ppExteriorCellBuffer[i]->GetExteriorGridX() == iX
                        && m_ppExteriorCellBuffer[i]->GetExteriorGridY() == iY) return true;
                }
            }
            int iFirstX = m_iCentralGridX - 1;
            int iFirstY = m_iCentralGridY - 1;
            if (iX < iFirstX) return false;
            if (iX >= iFirstX + 3) return false;
            if (iY < iFirstY) return false;
            return iY < iFirstY + 3;
        }
        if (m_pCurrentInteriorCell == pCell) return true;
        if (!bCurrentOnly) {
            for (unsigned int i = 0; i < g_uiInteriorCellBufferSize; i++) {
                if (m_ppInteriorCellBuffer[i] == pCell) return true;
            }
        }
    }
    return false;
}

void DataHandler::RemoveMobilesFromCell(Cell* pCell) {
    if (!g_pWorldController->m_pMobManager) return;
    ReferenceList* pList = &pCell->m_kActors;
    for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
        if (!pReference->GetDeleted()) {
            int iType = pReference->m_pBaseObject->m_kObjectType.Get();
            if (iType == 'AERC' || iType == '_CPN') {
                if (_stricmp(pReference->m_pBaseObject->GetObjectID(), "Player")
                    && _stricmp(pReference->m_pBaseObject->GetObjectID(), "PlayerSaveGame")
                    && _stricmp(pReference->m_pBaseObject->GetObjectID(), "Player1stPerson")) {
                    g_pWorldController->m_pMobManager->RemoveMob(pReference);
                    g_pDataHandler->RemoveSound(0, pReference);
                }
            }
        }
    }
}

void DataHandler::SetDynamicLightingForReference(Reference* pReference) {
    if (!pReference->GetAttachedLightData()) return;
    pReference->DetachDynamicLightFromAffectedNodes();
    if (pReference->GetAttachedLightData()->m_pLight) {
        NiNode* pNode = pReference->m_spSceneNode;
        float fRadius = GetLightRadius(pReference->GetAttachedLightData()->m_pLight);
        NiLight* pLight = pReference->GetAttachedLightData()->m_pLight;
        AttachLightToNodes(pLight, pNode, (int)fRadius, 1, 0, 0);
    }
    if (m_pCurrentInteriorCell) {
        pReference->UpdateLightingInCell(m_pCurrentInteriorCell);
    } else {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                ExteriorCellData* pData = m_apExteriorCellData[i * 3 + j];
                if (pData && pData->m_iLoadingState == 1 && pData->m_pCell) {
                    pReference->UpdateLightingInCell(pData->m_pCell);
                }
            }
        }
    }
}
