// An inventory menu tile.
#include <game/inventory_data.h>

InventoryTile::InventoryTile() {
    m_pUnknown08 = new IteratedList;
    m_pItem = 0;
    m_pItemData = 0;
    m_bIsBoundItem = false;
    m_iTileType = 0;
    m_iCount = 0;
    m_pElement = 0;
    m_uiFlags = 0;
    m_cUnknown14 = 1;
}

void InventoryTile::Reset() {
    m_pItem = 0;
    m_pItemData = 0;
    m_bIsBoundItem = false;
    m_iTileType = 0;
    m_cUnknown14 = 1;
    m_iCount = 0;
    m_pElement = 0;
    m_uiFlags = 0;
}
