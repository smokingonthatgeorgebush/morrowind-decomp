// The inventory menus' tiles (MWSE UI::InventoryTile and InventoryData).
#ifndef GAME_INVENTORY_DATA_H
#define GAME_INVENTORY_DATA_H

#include <vector>
#include <mw/common.h>

class BaseObject;
class Element;
class ItemData;
class IteratedList;

class InventoryTile {
public:
    BaseObject* m_pItem;               // +0x00
    ItemData* m_pItemData;             // +0x04
    IteratedList* m_pUnknown08;        // +0x08
    int m_iCount;                      // +0x0C
    Element* m_pElement;               // +0x10
    char m_cUnknown14;                 // +0x14
    char m_pad15[3];
    unsigned int m_uiFlags;            // +0x18: bit 3 is checked by FindTile
    char m_szItemID[32];               // +0x1C
    int m_iTileType;                   // +0x3C
    bool m_bIsBoundItem;               // +0x40
};
MW_ASSERT_OFFSET(InventoryTile, m_uiFlags, 0x18);
MW_ASSERT_OFFSET(InventoryTile, m_iTileType, 0x3C);

class Inventory;

class InventoryData {
public:
    InventoryTile* FindTileExact(BaseObject* pItem, ItemData* pItemData, int iTileType);   // 0x00633e40
    InventoryTile* FindTile(BaseObject* pItem);   // 0x00633e80: a type-2 tile with flag 8
    void ClearIcons(int iTileType);               // 0x00632270 (MWSE ClearIcons)
    void AddInventoryItems(Inventory* pInventory, int iTileType);   // 0x00633510

    std::vector<InventoryTile*> m_vecTiles;  // +0x00
    bool m_bUnknown10;                       // +0x10
    char m_pad11[3];
    int m_aiUnknown14[4];                    // +0x14
};
MW_ASSERT_SIZE(InventoryData, 0x24);

#endif // GAME_INVENTORY_DATA_H
