// The inventory menus' tiles (MWSE UI::InventoryTile and InventoryData).
#ifndef GAME_INVENTORY_DATA_H
#define GAME_INVENTORY_DATA_H

#include <vector>
#include <mw/common.h>
#include <game/iterated_list.h>

class BaseObject;
class Element;
class ItemData;
struct ItemStack;

class Inventory;
class Reference;

// Where some of a tile's items come from. Working name and members.
struct InventoryTileSource {
    Inventory* m_pInventory;        // +0x00
    Inventory* m_pOwnerInventory;   // +0x04
    Reference* m_pReference;        // +0x08
    int m_iCount;                   // +0x0C
    int m_iTotal;                   // +0x10
};
MW_ASSERT_SIZE(InventoryTileSource, 0x14);

// Which tiles these are (m_iTileType). The other values have no known name.
enum InventoryTileType {
    TILE_TYPE_INVENTORY = 2,
    TILE_TYPE_BARTER = 8,
    TILE_TYPE_UNKNOWN_10 = 0x10    // also found and equipped by the inventory menu
};

// Values of m_uiFlags seen in the inventory menu. Working names.
enum InventoryTileFlags {
    TILE_FLAGS_BARTERED = 5,       // offered in a trade: can not be equipped
    TILE_FLAGS_EQUIPPED = 8
};

class InventoryTile {
public:
    // GetItem and GetCount copy the field to a local on purpose: see the
    // accessors in menu_inventory.cpp.
    BaseObject* GetItem() { BaseObject* pItem = m_pItem; return pItem; }
    ItemData* GetItemData() { return m_pItemData; }
    void SetItemData(ItemData* pItemData) { m_pItemData = pItemData; }
    int GetCount() { int iCount = m_iCount; return iCount; }
    void SetElement(Element* pElement) { m_pElement = pElement; }
    unsigned int GetFlags() { return m_uiFlags; }
    void SetFlags(unsigned int uiFlags) { m_uiFlags = uiFlags; }

    // Fill the tile from a stack in an inventory, or from a placed reference.
    // Working names.
    void SetFromStack(BaseObject* pItem, ItemData* pItemData, int iTileType, Inventory* pInventory, int iCount,
                      unsigned int uiFlags);   // 0x006313e0
    void SetFromReference(Reference* pReference, int iTileType, unsigned int uiFlags, int iCount);   // 0x00631680
    void ClearSources() {
        for (IteratedList::Node* p = m_pUnknown08->GetFirst(); p; p = m_pUnknown08->GetNext()) delete p->m_pData;
        m_pUnknown08->RemoveAll();
    }
    InventoryTile();   // 0x00631350
    // Inlined into AddTile.
    InventoryTile(BaseObject* pItem, ItemData* pItemData, int iTileType, Inventory* pInventory, int iCount,
                  unsigned int uiFlags);
    // Clears everything but the list. Working name.
    void Reset();      // 0x006313c0
    // The sort order as a method; removes a tile that has lost its item.
    // Working name.
    bool IsSortedBefore(InventoryTile* pOther);   // 0x00631c10
    ~InventoryTile() {
        for (IteratedList::Node* p = m_pUnknown08->GetFirst(); p; p = m_pUnknown08->GetNext()) delete p->m_pData;
        m_pUnknown08->RemoveAll();
        if (m_pUnknown08) delete m_pUnknown08;
        m_pUnknown08 = 0;
    }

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

class Actor;
class MobileActor;

bool CompareInventoryTiles(InventoryTile* pLeft, InventoryTile* pRight);   // 0x006319f0: working name

class InventoryData {
public:
    InventoryTile* FindTileExact(BaseObject* pItem, ItemData* pItemData, int iTileType);   // 0x00633e40
    InventoryTile* FindTile(BaseObject* pItem);   // 0x00633e80: a type-2 tile with flag 8
    void DeleteAllTiles();                        // 0x006321d0
    void ClearIcons(int iTileType);               // 0x00632270 (MWSE ClearIcons)
    void ClearCellOwnership(void* pActor);        // 0x00633c50: working name
    // Working names.
    void RemoveTile(InventoryTile* pTile, bool bUpdate);   // 0x00632330
    // Sets the count of an item's type-2 tile, removing it if the count was
    // already that.
    void SetItemTileCount(BaseObject* pItem, int iCount);  // 0x00633ec0
    // Drops the tiles of equipped items; a clothing stack just loses one.
    int RemoveEquippedTiles(Actor* pActor, int iTileType);   // 0x00633d10
    // Whether a merchant buys this kind of item; true outside the barter
    // tiles (type 8). Working name.
    bool IsTradedKind(int iTileType, int iObjectType);   // 0x006331e0
    // Working names. FindTileForItem also finds a shield by its body part.
    InventoryTile* FindTileForItem(BaseObject* pItem, ItemData* pItemData, int iTileType);   // 0x00633d90
    // Fills pTile, or a new one, and appends it.
    InventoryTile* AddTile(BaseObject* pItem, ItemData* pItemData, int iTileType, Inventory* pInventory, int iCount,
                           int iFlags, InventoryTile* pTile);   // 0x00632830
    // One tile for each item with data and one for the rest; returns how many.
    int AddStackTiles(ItemStack* pStack, int iTileType, Inventory* pInventory, int iUnused, InventoryTile* pSource);   // 0x00633400
    void SortTiles(int iTileType);   // 0x00631ea0: working name
    // Working names. SplitTile takes iCount items off a tile and returns the
    // new tile that holds them. AddTile merges a tile with an equal one that is
    // already listed, and returns the tile that is left.
    InventoryTile* SplitTile(InventoryTile** ppTile, int iCount);   // 0x00632ae0
    InventoryTile* AddTile(InventoryTile* pTile);                   // 0x00632fc0
    void AddInventoryItems(Inventory* pInventory, int iTileType);   // 0x00633510

    std::vector<InventoryTile*> m_vecTiles;  // +0x00
    bool m_bUnknown10;                       // +0x10
    char m_pad11[3];
    int m_aiUnknown14[4];                    // +0x14
};
MW_ASSERT_SIZE(InventoryData, 0x24);

void SetInventoryTileCount(InventoryTile* pTile, int iCount);   // 0x005d0fc0: working name

MobileActor* GetBarterActor();   // 0x005bfea0: working name

#endif // GAME_INVENTORY_DATA_H
