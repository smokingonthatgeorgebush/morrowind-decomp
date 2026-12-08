// Removing a tile, and with it the items it stands for.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline Inventory* GetMenuInventory(Element* pMenu, const UI_ID& idProperty) {
    PropertyKey kKey;
    kKey.m_id = idProperty;
    return (Inventory*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

// NOT MATCHING YET (0x00632330): right size; ours keeps the iterator in edi and
// the inventory in ebx, the reverse of the original. Declaration order, an
// iterator outside the loop and an inline lookup did not change it.
void InventoryData::RemoveTile(InventoryTile* pTile, bool bRemoveItems) {
    for (std::vector<InventoryTile*>::iterator it = m_vecTiles.begin(); it != m_vecTiles.end(); it++) {
        InventoryTile* pCurrent = *it;
        if (pCurrent == pTile) {
            pTile = pCurrent;
            if (bRemoveItems) {
                Inventory* pInventory = 0;
                switch (pTile->m_iTileType) {
                case 2:
                case 16:
                    pInventory = &g_pWorldController->GetMobilePlayer()->m_pNPCInstance->m_kInventory;
                    break;
                case 4: {
                    Element* pMenu = UI_FindMenu(g_idMenuContents);
                    if (pMenu) {
                        pInventory = GetMenuInventory(pMenu, g_idMenuContents_Container);
                        break;
                    }
                    // Quirk: without a contents menu it looks for a barter one.
                }
                case 8: {
                    Element* pMenu = UI_FindMenu(g_idMenuBarter);
                    if (pMenu) {
                        pInventory = GetMenuInventory(pMenu, g_idMenuBarter_Container);
                    }
                    break;
                }
                }
                if (pInventory && (pTile->m_uiFlags & 8) && pTile->m_iTileType == 2) {
                    pInventory->RemoveItemCount(g_pWorldController->GetMobilePlayer(), pTile->m_pItem,
                                                pTile->m_pItemData, pTile->m_iCount, false);
                }
            }
            m_vecTiles.erase(it);
            for (IteratedList::Node* p = pTile->m_pUnknown08->GetFirst(); p; p = pTile->m_pUnknown08->GetNext()) {
                delete p->m_pData;
            }
            pTile->m_pUnknown08->RemoveAll();
            delete pTile;
            return;
        }
    }
}
