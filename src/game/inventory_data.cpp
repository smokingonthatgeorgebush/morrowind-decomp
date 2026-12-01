// The inventory menus' tiles: finding an item's tile.
#include <game/inventory_data.h>

InventoryTile* InventoryData::FindTileExact(BaseObject* pItem, ItemData* pItemData, int iTileType) {
    for (std::vector<InventoryTile*>::iterator it = m_vecTiles.begin(); it != m_vecTiles.end(); it++) {
        if ((*it)->m_pItem == pItem && (*it)->m_pItemData == pItemData && (*it)->m_iTileType == iTileType) return *it;
    }
    return 0;
}

InventoryTile* InventoryData::FindTile(BaseObject* pItem) {
    for (std::vector<InventoryTile*>::iterator it = m_vecTiles.begin(); it != m_vecTiles.end(); it++) {
        if ((*it)->m_pItem == pItem && ((*it)->m_uiFlags & 8) && (*it)->m_iTileType == 2) return *it;
    }
    return 0;
}

void InventoryData::DeleteAllTiles() {
    std::vector<InventoryTile*>::iterator it = m_vecTiles.begin();
    while (it != m_vecTiles.end()) {
        InventoryTile* pTile = *it;
        m_vecTiles.erase(it);
        if (pTile) delete pTile;
    }
}

// Deletes every tile of a type.
void InventoryData::ClearIcons(int iTileType) {
    std::vector<InventoryTile*>::iterator it = m_vecTiles.begin();
    while (it != m_vecTiles.end()) {
        InventoryTile* pTile = *it;
        if (pTile->m_iTileType == iTileType) {
            m_vecTiles.erase(it);
            if (pTile) delete pTile;
        } else {
            it++;
        }
    }
}
