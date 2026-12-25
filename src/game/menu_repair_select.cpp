// Choosing an item in the repair menu's list. Function names are working names.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuInventory_extra;               // 0x007d396c
extern UI_ID g_idMenuRepair_extra;                  // 0x007d5942
extern UI_ID g_idMenuRepair;                        // 0x007d596c
extern UI_ID g_idMenuRepair_Object;                 // 0x007d5980

class UI_TileOwner {
public:
    void AddTile(InventoryTile* pTile);             // 0x00632fc0: working name
};

bool __cdecl MenuInventory_Rebuild(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005d1ad0: working name

static inline Inventory* UI_GetInventory(MobilePlayer* pPlayer) {
    return &pPlayer->m_pNPCInstance->m_kInventory;
}

bool __cdecl UI_RepairSelectItem() {   // 0x0060e110
    Element* pMenu = UI_FindMenu(g_idMenuRepair);
    if (pMenu) {
        PropertyKey kObject = *(PropertyKey*)&g_idMenuRepair_Object;
        BaseObject* pObject = (BaseObject*)pMenu->GetProperty(kObject, 8, 0, 0).m_pPointer;
        PropertyKey kExtra;
        kExtra.m_id = g_idMenuRepair_extra;
        ItemData* pItemData = (ItemData*)pMenu->GetProperty(kExtra, 8, 0, 0).m_pPointer;
        if (IsItemDataStackable(pItemData, pObject, false)) {
            InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileExact(pObject, pItemData, 2);
            UI_GetInventory(g_pWorldController->GetMobilePlayer())->DeleteItemData(pObject, pItemData);
            if (pTile) {
                if (pTile->m_pElement) {
                    PropertyValue kNone;
                    kNone.m_iInteger = UI_PROPERTY_NULL;
                    pTile->m_pElement->SetProperty((Property)(unsigned short)g_idMenuInventory_extra, kNone, 0x10);
                }
                pTile->m_pItemData = 0;
                pTile->m_uiFlags = 1;
                ((UI_TileOwner*)g_pWorldController->m_pInventoryData)->AddTile(pTile);
            }
        } else {
            InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileExact(pObject, pItemData, 2);
            if (pTile) pTile->m_uiFlags = 1;
        }
    }
    pMenu = UI_FindMenu(g_idMenuRepair);
    if (pMenu) delete pMenu;
    UI_RequestMenuModeOff((UI_ID)0);
    UI_UpdateInventoryTiles();
    MenuInventory_Rebuild(0, UI_PROPERTY_VISIBILITY_SHOW, 0, 0, 0);
    return true;
}
