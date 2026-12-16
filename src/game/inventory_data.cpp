// The inventory menus' tiles: finding an item's tile.
#include <game/actor.h>
#include <game/armor.h>
#include <game/mobile.h>
#include <game/inventory_data.h>
#include <game/object.h>
#include <game/world_controller.h>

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

void InventoryData::SetItemTileCount(BaseObject* pItem, int iCount) {
    bool bUnchanged = false;
    InventoryTile* pTile = FindTile(pItem);
    if (pTile) {
        if (pTile->m_iCount == iCount) bUnchanged = true;
        SetInventoryTileCount(pTile, iCount);
        if (bUnchanged) g_pWorldController->m_pInventoryData->RemoveTile(pTile, true);
    }
}

// NOT MATCHING YET (0x00633d10): ours keeps the tile type in ebp and reloads
// the actor; the original does the reverse (2 bytes shorter).
int InventoryData::RemoveEquippedTiles(Actor* pActor, int iTileType) {
    int iRemoved = 0;
    for (std::vector<InventoryTile*>::iterator it = m_vecTiles.begin(); it != m_vecTiles.end(); it++) {
        InventoryTile* pTile = *it;
        if (iTileType == pTile->m_iTileType && pActor->GetEquippedItemExact(pTile->m_pItem, pTile->m_pItemData)) {
            if (pTile->m_iCount >= 2 && pTile->m_pItem->m_kObjectType.Get() == 'TOLC') {
                pTile->m_iCount--;
            } else {
                RemoveTile(pTile, false);
                it--;
            }
            iRemoved++;
        }
    }
    return iRemoved;
}

// NOT MATCHING YET (0x00633d90): ours loads the NPC instance into eax and
// moves it to ecx; the original loads ecx directly (ours is 2 bytes longer).
// Tried: the NPC instance in an Actor* local before the IsFemale call (same
// code: the load still goes through eax).
InventoryTile* InventoryData::FindTileForItem(BaseObject* pItem, ItemData* pItemData, int iTileType) {
    for (std::vector<InventoryTile*>::iterator it = m_vecTiles.begin(); it != m_vecTiles.end(); it++) {
        BaseObject* pObject = (*it)->m_pItem;
        if (pObject->m_kObjectType.Get() == 'OMRA' && ((Armor*)pObject)->m_iSlot == 8) {
            if (pObject == pItem && ((*it)->m_pItemData == pItemData || !pItemData)
                && (*it)->m_iTileType == iTileType) return *it;
            pObject = (BaseObject*)((Armor*)pObject)->GetPartBodyPart(
                g_pWorldController->GetMobilePlayer()->m_pNPCInstance->IsFemale(), 0);
        }
        if (pObject == pItem && ((*it)->m_pItemData == pItemData || !pItemData)
            && (*it)->m_iTileType == iTileType) return *it;
    }
    return 0;
}
