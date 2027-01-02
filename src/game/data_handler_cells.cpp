// DataHandler: which cells are loaded, their mobiles and lighting.
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/reference.h>
#include <game/world_controller.h>

// The body of IsExteriorGridInMemory, which the original inlines here.
static inline bool GridInMemory(DataHandler* pHandler, int iX, int iY, bool bCurrentOnly) {
    if (bCurrentOnly) {
        if (pHandler->m_pCurrentInteriorCell) return false;
    } else {
        for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
            if (pHandler->m_ppExteriorCellBuffer[i] && pHandler->m_ppExteriorCellBuffer[i]->GetExteriorGridX() == iX
                && pHandler->m_ppExteriorCellBuffer[i]->GetExteriorGridY() == iY) return true;
        }
    }
    int iFirstX = pHandler->m_iCentralGridX - 1;
    int iFirstY = pHandler->m_iCentralGridY - 1;
    if (iX < iFirstX) return false;
    if (iX >= iFirstX + 3) return false;
    if (iY < iFirstY) return false;
    bool bIn = iY < iFirstY + 3;
    return bIn;
}

bool DataHandler::IsCellInMemory(Cell* pCell, bool bCurrentOnly) {
    if (pCell) {
        if (!pCell->IsInterior()) {
            return GridInMemory(this, pCell->GetExteriorGridX(), pCell->GetExteriorGridY(), bCurrentOnly);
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

void DataHandler::AddMobilesToCell(Cell* pCell) {
    if (!g_pWorldController->m_pMobManager) return;
    if (!pCell) {
        if (m_pCurrentInteriorCell) {
            AddMobilesToCell(m_pCurrentInteriorCell);
            return;
        }
        for (int x = 0; x < 3; x++) {
            for (int y = 0; y < 3; y++) {
                if (m_apExteriorCellData[x * 3 + y]->m_pCell) AddMobilesToCell(m_apExteriorCellData[x * 3 + y]->m_pCell);
            }
        }
        return;
    }
    ReferenceList* pList = &pCell->m_kActors;
    for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
        int iType = pReference->m_pBaseObject->m_kObjectType.Get();
        if (iType == 'AERC' || iType == '_CPN') {
            if (_stricmp(pReference->m_pBaseObject->GetObjectID(), "Player")
                && _stricmp(pReference->m_pBaseObject->GetObjectID(), "PlayerSaveGame")
                && _stricmp(pReference->m_pBaseObject->GetObjectID(), "Player1stPerson")
                && pReference->GetSceneGraphNode()) {
                g_pWorldController->m_pMobManager->AddMob(pReference);
            }
        }
    }
}

void DataHandler::SetDynamicLightingForReference(Reference* pReference) {
    if (!pReference->GetAttachedLightData()) return;
    pReference->DetachDynamicLightFromAffectedNodes();
    if (pReference->GetAttachedLightData()->m_spLight) {
        NiNode* pNode = pReference->m_spSceneNode;
        float fRadius = GetLightRadius(pReference->GetAttachedLightData()->m_spLight);
        NiLight* pLight = pReference->GetAttachedLightData()->m_spLight;
        AttachLightToNodes(pLight, pNode, (int)fRadius, 1, 0, 0);
    }
    if (m_pCurrentInteriorCell) {
        pReference->AttachDynamicLightToCell(m_pCurrentInteriorCell);
    } else {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                ExteriorCellData* pData = m_apExteriorCellData[i * 3 + j];
                if (pData && pData->m_iLoadingState == 1 && pData->m_pCell) {
                    pReference->AttachDynamicLightToCell(pData->m_pCell);
                }
            }
        }
    }
}
