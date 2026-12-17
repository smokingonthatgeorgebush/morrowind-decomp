// The repair service menu.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

bool UI_CloseRepairServiceMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuServiceRepair);
    if (pMenu) delete pMenu;
    Element* pDialog = UI_FindMenu(g_idMenuDialog);
    UI_ReenableMenuDialog();
    if (pDialog) ReturnTrueHandler(pDialog, 0, 0, 0, pDialog);
    g_pWorldController->m_pInventoryData->ClearIcons(2);
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    g_pWorldController->m_pInventoryData->AddInventoryItems(&pPlayer->m_pNPCInstance->m_kInventory, 2);
    UI_UpdateInventoryTiles();
    return true;
}
