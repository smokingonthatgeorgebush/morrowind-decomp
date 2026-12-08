// DataHandler::UpdateCellLighting.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    case 2: return pCell->GetTemporaryRefs();
    }
    return 0;
}

static inline void ClearActorFlag(MobileObject* pMobile, unsigned int uiFlag) {
    pMobile->m_uiActorFlags &= ~uiFlag;
}

void __stdcall DataHandler::UpdateCellLighting(Cell* pCell, Cell* pFrom) {
    for (int i = 0; i < 3; i++) {
        ReferenceList* pList = GetReferenceList(pCell, i);
        if (pList) {
            for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
                if (pFrom) pReference->UpdateLightingInCell(pFrom);
                else pReference->UpdateLightingInCell(pCell);
            }
        }
    }
    ClearActorFlag((MobileObject*)g_pWorldController->GetMobilePlayer(), 0x80);
}
