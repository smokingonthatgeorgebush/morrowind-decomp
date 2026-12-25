// Service repair menu: pick the tile of the item row that was clicked.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuServiceRepair_Object;      // 0x007d6048
extern UI_ID g_idMenuServiceRepair_ListNumber;  // 0x007d60d0

void UI_UpdateHelpMenu();   // 0x00596000

struct RepairStackArray {
    int m_iUnknown00;
    ItemData** m_ppItemData;        // +0x04
};
struct RepairRowData {
    int m_iUnknown00;
    BaseObject* m_pItem;            // +0x04
    RepairStackArray* m_pStacks;    // +0x08
};

bool UI_ServiceRepairPickRow(Element* pElement, int iB, int iC, int iD, Element* pRow) {
    PropertyKey kObject = *(PropertyKey*)&g_idMenuServiceRepair_Object;
    RepairRowData* pData = (RepairRowData*)pRow->GetProperty(kObject, 8, 0, 0).m_pPointer;
    if (pData) {
        PropertyKey kIndex = *(PropertyKey*)&g_idMenuServiceRepair_ListNumber;
        int iIndex = pRow->GetProperty(kIndex, 1, 0, 0).m_iInteger;
        ItemData** ppData = pData->m_pStacks->m_ppItemData;
        ItemData* pItemData = ppData[iIndex];
        InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileExact(pData->m_pItem, pItemData, 2);
        if (pTile) {
            g_pWorldController->m_pMenuController->m_pMenuInputController->DisplayObjectTooltip(pTile->m_pItem, pTile->m_pItemData, pTile->m_iCount);
        }
        UI_UpdateHelpMenu();
    }
    return true;
}
