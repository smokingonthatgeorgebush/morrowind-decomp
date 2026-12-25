// Water depth and swimming, as the AI sees it.
#include <math.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/water_controller.h>

bool IsUnderWaterLevel(const NiPoint3* pPoint) {
    return GetCurrentWaterLevel() > pPoint->z ? true : false;
}

bool IsAboveWaterSurface(MobileActor* pActor) {
    bool bResult = false;
    Cell* pCell = pActor->GetCell();
    if (pCell && pActor->m_aiEffectAttributes[14] > 0 && (pCell->m_uiCellFlags & 2))
        bResult = pActor->m_pReference->m_kPosition.z > pCell->GetWaterLevel() ? bResult : true;
    return bResult;
}

float GetWaterDepthAt(const NiPoint3* pPoint) {
    float fLandHeight = 0.0f;
    float fDepth = 0.0f;
    Cell* pCell = g_pDataHandler->m_pCurrentInteriorCell;
    if (!pCell) {
        g_pDataHandler->GetLandHeightAtPosition(pPoint, &fLandHeight);
        if (fLandHeight < 0.0f) fDepth = (float)fabs(fLandHeight);
    } else if (pCell->m_uiCellFlags & 2) {
        float fLevel = GetCurrentWaterLevel();
        if (fLevel > pPoint->z) fDepth = (float)fabs(fLevel - pPoint->z);
    }
    return fDepth;
}

bool IsSwimmingDepthAt(MobileActor* pActor, const NiPoint3* pPoint) {
    float fDepth = GetWaterDepthAt(pPoint);
    return fDepth > pActor->m_fHeight * 0.75f ? true : false;
}
