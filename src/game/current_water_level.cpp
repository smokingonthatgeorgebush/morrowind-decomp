// The water level where the player is.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/water_controller.h>

// Outdoors it is zero; an interior without water has none at all.
float GetCurrentWaterLevel() {
    Cell* pCell = g_pDataHandler->m_pCurrentInteriorCell;
    float fLevel = 0.0f;
    if (pCell) {
        if (pCell->m_uiCellFlags & 2) return pCell->GetWaterLevel();
        fLevel = -3.402823466e+38f;
    }
    return fLevel;
}
