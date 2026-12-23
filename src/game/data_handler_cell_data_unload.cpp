// ExteriorCellData: taking a cell out of the 3x3 grid.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// NiNode's effect list call, which ni/NiNode.h does not declare yet.
class EffectNode {
public:
    void DetachAllEffects();   // 0x006c92c0
};

static inline ReferenceList* GetSoundList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return pCell->GetTemporaryRefs();
    }
    return 0;
}

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    case 2: return pCell->GetTemporaryRefs();
    }
    return 0;
}

void ExteriorCellData::Unload() {
    if (m_iLoadingState) {
        m_iLoadingState = 5;
        g_pDataHandler->m_acUnknownB50C[0] = 1;
        if (m_pCell) {
            m_pCell->PurgeMapTextures(0);
            int i;
            Cell* pCell = m_pCell;
            for (i = 0; i < 2; i++) {
                ReferenceList* pList = GetSoundList(pCell, i);
                if (!pList) continue;
                for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference))
                    g_pDataHandler->RemoveSound(0, pReference);
            }
            g_pDataHandler->RemoveMobilesFromCell(m_pCell);
            pCell = m_pCell;
            for (i = 0; i < 3; i++) {
                ReferenceList* pList = GetReferenceList(pCell, i);
                if (!pList) continue;
                for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference))
                    pReference->DetachDynamicLightFromAffectedNodes();
            }
            g_pDataHandler->MoveExteriorCellToBufferEnd(m_pCell);
            NiNode* pStatics = m_pCell->GetOrCreateStaticObjectsRoot();
            if (m_pCell->GetPathGrid() && g_pWorldController->m_pMenuController
                && (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 0x800000))
                m_pCell->GetPathGrid()->Hide();
            NiNode* pPicks = m_pCell->GetOrCreatePickObjectsRoot();
            ((EffectNode*)pStatics)->DetachAllEffects();
            if (pPicks) ((EffectNode*)pPicks)->DetachAllEffects();
            g_pDataHandler->m_pWorldObjectRoot->DetachChild(pStatics);
            if (pPicks && g_pDataHandler->m_pWorldPickObjectRoot) g_pDataHandler->m_pWorldPickObjectRoot->DetachChild(pPicks);
        }
        m_iLoadingState = 0;
        g_pDataHandler->m_acUnknownB50C[0] = 1;
    }
    if (m_pLandRenderData) m_pLandRenderData->SetLand(0);
    m_pCell = 0;
}
