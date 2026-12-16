// Inventory item picked: shows the help tooltip menu for the item under the cursor.
#include <game/ui.h>
#include <game/inventory_data.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuInventory_Object;          // 0x007d39c8
extern UI_ID g_idMenuInventory_extra;           // 0x007d396c
extern UI_ID g_idUnknown7D7C60;                 // 0x007d7c60

Element* FUN_00595a10(UI_ID id);                // 0x00595a10
Element* FUN_00595a40(UI_ID id);                // 0x00595a40

bool UI_InventoryItemHover(int iA, int iB, int iC, int iD, Element* pSource) {
    Element* pTile = pSource->FUN_00582b80(0xFFFF80B4);
    PropertyKey kObject = *(PropertyKey*)&g_idMenuInventory_Object;
    void* pObject = pTile->GetProperty(kObject, 8, 0, 0).m_pPointer;
    PropertyKey kExtra = *(PropertyKey*)&g_idMenuInventory_extra;
    void* pExtra = pTile->GetProperty(kExtra, 8, 0, 0).m_pPointer;
    if (pObject && !FUN_00595a10(0xFFFF8106)) {
        Element* pHelp = FUN_00595a40(0xFFFF8105);
        pHelp->SetFlag57F2(1);
        pHelp->SetProperty(g_idUnknown7D7C60, (int)pTile, 8);
        InventoryTile* pInv = g_pWorldController->m_pInventoryData->FindTileForItem((BaseObject*)pObject, (ItemData*)pExtra, 2);
        if (pInv && pInv->m_iCount > 1) {
            g_pWorldController->m_pMenuController->m_pMenuInputController->FUN_00590d90(pObject, pExtra, pInv->m_iCount);
        } else {
            g_pWorldController->m_pMenuController->m_pMenuInputController->FUN_00590d90(pObject, pExtra, 0);
        }
    }
    return true;
}
