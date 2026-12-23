// A bound item appears in the player's inventory menu. MWSE name.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/world_controller.h>

// Adds a tile for the bound item, flagged as worn and bound, and re-sorts
// the inventory tiles.
void UI_PostAddAndEquipBoundItem(BaseObject* pItem, ItemData* pItemData, int iCount) {   // 0x005d1f00
    InventoryTile* pTile = new InventoryTile;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    pTile->SetFromStack(pItem, pItemData, 2, &pPlayer->m_pNPCInstance->m_kInventory, 1, 8);
    pTile->m_iCount = iCount;
    pTile->m_uiFlags = 8;
    pTile->m_bIsBoundItem = true;
    pTile->m_pElement = 0;
    g_pWorldController->m_pInventoryData->m_vecTiles.push_back(pTile);
    g_pWorldController->m_pInventoryData->SortTiles(2);
}
