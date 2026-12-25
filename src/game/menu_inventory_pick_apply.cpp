// Applies the inventory select filter: finds the tile for the filter object and forwards
// the event to the two tile handlers.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_SelectInventoryTile(InventoryTile* pTile, int iA, Element* pElement);   // 0x005cbae0
void UI_EnchantItemClick(int iA, int iB, int iC, int iD, int iE);            // 0x005c5490
void UI_EnchantCastTypeClick(int iA, int iB, int iC, int iD, int iE);            // 0x005c6050

bool UI_InventoryPickApply(int iA, int iB, int iC, int iD, int iE) {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    ItemData* pExtra = (ItemData*)UI_GetInventorySelectExtra();
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, pExtra, 2);
    if (pTile) {
        UI_SelectInventoryTile(pTile, 1, pTile->m_pElement);
        UI_EnchantItemClick(iA, iB, iC, iD, iE);
        UI_EnchantCastTypeClick(iA, iB, iC, iD, iE);
    }
    return true;
}
