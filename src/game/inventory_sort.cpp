// Sorting the inventory tiles.
#include <algorithm>
#include <game/inventory_data.h>

struct InventoryTileLess {
    bool operator()(InventoryTile* pLeft, InventoryTile* pRight) const { return CompareInventoryTiles(pLeft, pRight); }
};

// NOT MATCHING YET (0x00631ea0): ours is 593 bytes to 786; the original
// inlines more of std::sort.
void InventoryData::SortTiles(int iTileType) {
    std::sort(m_vecTiles.begin(), m_vecTiles.end(), InventoryTileLess());
}
