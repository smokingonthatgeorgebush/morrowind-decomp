// Readying the first stack of usable ammunition among the inventory tiles.
// Function names are working names.
#include <vector>
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/object.h>
#include <game/world_controller.h>

extern int g_iUnknown7D3B74;                        // 0x007d3b74

static inline Actor* UI_PlayerActor() {
    return g_pWorldController->GetMobilePlayer()->m_pNPCInstance;
}

static inline int UI_TypeOf(BaseObject* pObject) {
    return pObject->m_kObjectType.Get();
}

void UI_ReadyFirstAmmo() {   // 0x005d13b0
    std::vector<InventoryTile*>& vTiles = *(std::vector<InventoryTile*>*)g_pWorldController->m_pInventoryData;
    InventoryTile** itEnd = vTiles.end();
    bool bDone = false;
    for (InventoryTile** it = vTiles.begin(); it != itEnd && !bDone; ++it) {
        InventoryTile* pTile = *it;
        if (pTile->m_iTileType == 2) {
            ItemData* pItemData = pTile->m_pItemData;
            BaseObject* pItem = pTile->m_pItem;
            if (UI_PlayerActor()->GetEquippedItemExact(pItem, pItemData) && (pTile->m_uiFlags & 8)
                && UI_TypeOf(pTile->m_pItem) == 'OMMA') {
                ItemData* pAmmoData = pTile->m_pItemData;
                BaseObject* pAmmo = pTile->m_pItem;
                bDone = true;
                UI_PlayerActor()->EquipItem(pAmmo, pAmmoData, 0, g_pWorldController->GetMobilePlayer());
                EquipmentStack* pStack = UI_PlayerActor()->GetEquippedAmmo();
                g_pWorldController->GetMobilePlayer()->m_pReadiedAmmo = pStack;
                int iCount = pTile->m_iCount;
                g_pWorldController->GetMobilePlayer()->m_sReadiedAmmoCount = (short)iCount;
                g_iUnknown7D3B74 = (unsigned short)g_pWorldController->GetMobilePlayer()->m_sReadiedAmmoCount;
            }
        }
    }
}
