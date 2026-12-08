// An inventory menu tile.
#include <string.h>
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/inventory_gold.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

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

static inline bool IsID(BaseObject* pObject, int iGameSetting) {
    return !_stricmp(pObject->GetObjectID(), (const char*)g_pWorldController->GetGameSettingValue(iGameSetting));
}

// The twelve bound weapons and armor are named by game settings 0x5C7-0x5D2.
static inline bool IsBoundItem(BaseObject* pObject) {
    return IsID(pObject, 0x5C7) || IsID(pObject, 0x5C8) || IsID(pObject, 0x5C9) || IsID(pObject, 0x5CA)
        || IsID(pObject, 0x5CB) || IsID(pObject, 0x5CC) || IsID(pObject, 0x5CD) || IsID(pObject, 0x5CE)
        || IsID(pObject, 0x5CF) || IsID(pObject, 0x5D0) || IsID(pObject, 0x5D1) || IsID(pObject, 0x5D2);
}

void InventoryTile::SetFromStack(BaseObject* pItem, ItemData* pItemData, int iTileType, Inventory* pInventory,
                                 int iCount, unsigned int uiFlags) {
    Reset();
    strcpy(m_szItemID, pItem->GetObjectID());
    m_pItem = pItem;
    m_pItemData = pItemData;
    if (!pItemData) m_cUnknown14 = 1;
    if (IsBoundItem(pItem)) m_bIsBoundItem = true;
    m_iTileType = iTileType;
    InventoryTileSource* pSource = new InventoryTileSource;
    ClearSources();
    pSource->m_pInventory = pInventory;
    pSource->m_pOwnerInventory = pInventory;
    pSource->m_iCount = iCount;
    pSource->m_iTotal = iCount;
    pSource->m_pReference = 0;
    m_pUnknown08->AddTail(pSource);
    m_iCount = iCount;
    m_uiFlags = uiFlags;
}

void InventoryTile::SetFromReference(Reference* pReference, int iTileType, unsigned int uiFlags, int iCount) {
    Reset();
    strcpy(m_szItemID, pReference->GetObjectID());
    m_pItem = pReference->m_pBaseObject;
    for (int i = 0; i < 5; i++) {
        if (m_pItem == g_akGoldPiles[i].m_pObject) {
            m_pItem = g_akGoldPiles[0].m_pObject;
            if (!m_pItemData) m_iCount = g_akGoldPiles[i].m_iValue;
            break;
        }
    }
    m_pItemData = pReference->GetAttachedItemData();
    m_iCount = iCount;
    m_iTileType = iTileType;
    ClearSources();
    if (IsBoundItem(pReference)) m_bIsBoundItem = true;
    Inventory* pInventory = 0;
    if (iTileType == 2) {
        pInventory = &g_pWorldController->GetMobilePlayer()->m_pNPCInstance->m_kInventory;
    } else if (iTileType == 4) {
        Element* pMenu = UI_FindMenu(g_idMenuContents);
        if (pMenu) {
            PropertyKey kKey;
            kKey.m_id = g_idMenuContents_Container;
            pInventory = (Inventory*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        }
    }
    if (!m_iCount) m_iCount = 1;
    InventoryTileSource* pSource = new InventoryTileSource;
    ClearSources();
    pSource->m_pInventory = pInventory;
    pSource->m_pOwnerInventory = 0;
    pSource->m_pReference = pReference;
    pSource->m_iCount = m_iCount;
    pSource->m_iTotal = m_iCount;
    m_pUnknown08->AddTail(pSource);
    m_uiFlags = uiFlags;
}

inline InventoryTile::InventoryTile(BaseObject* pItem, ItemData* pItemData, int iTileType, Inventory* pInventory,
                                    int iCount, unsigned int uiFlags) {
    m_pUnknown08 = new IteratedList;
    Reset();
    SetFromStack(pItem, pItemData, iTileType, pInventory, iCount, uiFlags);
}

static inline bool IsPlayerWearing(BaseObject* pItem, ItemData* pItemData) {
    Actor* pPlayer = g_pWorldController->GetMobilePlayer()->m_pNPCInstance;
    return pPlayer->GetEquippedItemExact(pItem, pItemData) != 0;
}

// NOT MATCHING YET (0x00632830): ours keeps the new tile in edi where the
// original keeps it in eax (2 bytes shorter).
InventoryTile* InventoryData::AddTile(BaseObject* pItem, ItemData* pItemData, int iTileType, Inventory* pInventory,
                                      int iCount, int iFlags, InventoryTile* pTile) {
    InventoryTile* pResult = pTile;
    FindTileForItem(pItem, pItemData, iTileType);   // the result is unused
    if (pResult) {
        pResult->Reset();
        pResult->SetFromStack(pItem, pItemData, iTileType, pInventory, iCount, iFlags);
    } else {
        pResult = new InventoryTile(pItem, pItemData, iTileType, pInventory, iCount, iFlags);
    }
    if (IsPlayerWearing(pResult->m_pItem, pResult->m_pItemData) && pResult->m_iTileType == 2) {
        pResult->m_uiFlags = 8;
    }
    m_vecTiles.push_back(pResult);
    return pResult;
}
