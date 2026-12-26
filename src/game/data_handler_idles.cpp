// DataHandler updates over the references of the loaded cells.
#include <game/affected_light.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <game/node_effects.h>
#include <ni/NiDynamicEffect.h>
#include <ni/NiLight.h>
#include <ni/NiNode.h>

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    case 2: return pCell->GetTemporaryRefs();
    }
    return 0;
}

// The same lists of the current interior cell, read again for each one.
static inline ReferenceList* GetInteriorReferenceList(DataHandler* pHandler, int iList) {
    switch (iList) {
    case 0: return &pHandler->m_pCurrentInteriorCell->m_kPersistentRefs;
    case 1: return &pHandler->m_pCurrentInteriorCell->m_kActors;
    case 2: return pHandler->m_pCurrentInteriorCell->GetTemporaryRefs();
    }
    return 0;
}

static inline void UpdateCellIdles(Cell* pCell) {
    for (int i = 0; i < 3; i++) {
        ReferenceList* pList = GetReferenceList(pCell, i);
        if (pList) {
            for (Reference* pReference = pList->GetHead(); pReference; pReference = pReference->GetNextInList()) {
                pReference->AnimIdleUpdate();
            }
        }
    }
}

void DataHandler::UpdateAllIdles() {
    if (m_pCurrentInteriorCell) {
        for (int i = 0; i < 3; i++) {
            ReferenceList* pList = 0;
            switch (i) {
            case 0: pList = &m_pCurrentInteriorCell->m_kPersistentRefs; break;
            case 1: pList = &m_pCurrentInteriorCell->m_kActors; break;
            case 2: pList = m_pCurrentInteriorCell->GetTemporaryRefs(); break;
            }
            if (pList) {
                for (Reference* pReference = pList->GetHead(); pReference; pReference = pReference->GetNextInList()) {
                    pReference->AnimIdleUpdate();
                }
            }
        }
    } else {
        for (int x = 0; x < 3; x++) {
            for (int y = 0; y < 3; y++) {
                ExteriorCellData* pData = m_apExteriorCellData[x * 3 + y];
                if (pData->m_iLoadingState == 1 && pData->m_pCell) UpdateCellIdles(pData->m_pCell);
            }
        }
    }
}

// NOT MATCHING YET (0x00485c50): eax and ecx are swapped in the neighbour cell
// lookup (4 bytes): the original reloads this into ecx and the cell data into
// eax. Tried: an ExteriorCellData local, the index in a local or reordered,
// the lookup twice in the call, and a static inline helper taking this (the
// per-case reload idiom).
void DataHandler::UpdateAllLights() {
    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {
            ExteriorCellData* pData = m_apExteriorCellData[x * 3 + y];
            if (pData->m_iLoadingState != 1) continue;
            Cell* pCell = pData->m_pCell;
            if (!pCell) continue;
            for (int i = 0; i < 3; i++) {
                ReferenceList* pList = GetReferenceList(pCell, i);
                if (pList) {
                    for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
                        pReference->DetachDynamicLightFromAffectedNodes();
                    }
                }
            }
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (x + dx >= 0 && x + dx < 3 && y + dy >= 0 && y + dy < 3) {
                        Cell* pFrom = m_apExteriorCellData[(x + dx) * 3 + y + dy]->m_pCell;
                        if (pFrom) UpdateCellLighting(pCell, pFrom);
                    }
                }
            }
        }
    }
}

void DataHandler::UpdateLightingForReference(Reference* pReference) {
    NiNode* pNode = pReference->m_spSceneNode;
    if (!pNode) return;
    NodeEffects* pEffects = (NodeEffects*)pNode;
    NiDynamicEffect* pKept = g_pWorldController->m_pKeptLight;
    DynamicEffectLink* pList = &pEffects->m_kEffects;
    DynamicEffectLink* pItem;
    for (pItem = pList; pItem; pItem = pItem->m_pNext) {
        if (pItem->m_pEffect == pKept) break;
    }
    if (pItem) {
        if (pList->m_pNext || pList->m_pEffect) {
            pItem = pList;
            while (pItem) {
                if (pItem->m_pEffect != g_pWorldController->m_pKeptLight) {
                    pEffects->DetachEffect(pItem->m_pEffect);
                    pItem = pList;
                } else {
                    pItem = pItem->m_pNext;
                }
            }
        }
    } else {
        pEffects->DetachAllEffects();
    }
    if (pReference->GetAttachedLightData()) {
        ((AffectedLight*)(NiLight*)pReference->GetAttachedLightData()->m_spLight)->AttachAffectedNode(pNode);
    }
    if (m_pCurrentInteriorCell) {
        for (int i = 0; i < 3; i++) {
            ReferenceList* pList = GetInteriorReferenceList(this, i);
            if (pList) {
                for (Reference* pSource = pList->GetHead(); pSource; pSource = pList->GetNext(pSource)) {
                    LightReferenceFrom(pReference, pSource);
                }
            }
        }
    } else {
        ExteriorCellData* pData = m_apExteriorCellData[4];
        if (pData->m_iLoadingState == 1) {
            Cell* pCell = pData->m_pCell;
            if (pCell) {
                for (int i = 0; i < 3; i++) {
                    ReferenceList* pList = GetReferenceList(pCell, i);
                    if (pList) {
                        for (Reference* pSource = pList->GetHead(); pSource; pSource = pList->GetNext(pSource)) {
                            LightReferenceFrom(pReference, pSource);
                        }
                    }
                }
            }
        }
    }
    pNode->UpdateEffects();
}
