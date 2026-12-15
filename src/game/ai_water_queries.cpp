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
    float afHeight[2];
    afHeight[0] = 0.0f;
    Cell* pCell = g_pDataHandler->m_pCurrentInteriorCell;
    afHeight[1] = 0.0f;
    if (!pCell) {
        g_pDataHandler->GetLandHeightAtPosition(pPoint, afHeight);
        if (afHeight[0] < 0.0f) return (float)fabs(afHeight[0]);
    } else if (pCell->m_uiCellFlags & 2) {
        float fLevel = GetCurrentWaterLevel();
        if (fLevel > pPoint->z) return (float)fabs(fLevel - pPoint->z);
    }
    return afHeight[1];
}

// NOT MATCHING YET (0x0053b580): the inlined GetWaterDepthAt keeps the default
// depth on the x87 stack; ours stores it with an integer move (149 bytes against
// 153). Tried a local, reversing the comparison and an if, and (retry) the
// body inlined into a fDepth local with a shared fZero, in both comparison
// orders (157 bytes).
bool IsSwimmingDepthAt(MobileActor* pActor, const NiPoint3* pPoint) {
    return GetWaterDepthAt(pPoint) > pActor->m_fHeight * 0.75f ? true : false;
}
