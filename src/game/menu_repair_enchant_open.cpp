// Opens the repair or the enchantment menu depending on the current mode.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuRepair;                    // 0x007d596c
extern InventoryTile* g_pEnchantTile;           // 0x007d3b68
extern bool g_bUnknown7D36F0;                   // 0x007d36f0

int UI_GetMessageBoxButton();                             // 0x005f2160
void UI_ShowRepairMenu(InventoryTile* pTile);   // 0x0060d580: working name
void UI_OpenEnchantmentMenu(InventoryTile* pTile);   // 0x005c2990

bool UI_OpenRepairOrEnchant() {
    if (UI_GetMessageBoxButton() == 0) {
        if (!UI_FindMenu(g_idMenuRepair)) {
            if (!g_pWorldController->m_bFlagMenuMode) UI_RequestMenuModeOn(g_idMenuRepair);
            UI_ShowRepairMenu(g_pEnchantTile);
        }
    } else if (UI_GetMessageBoxButton() != 0) {
        if (!g_pWorldController->m_bFlagMenuMode) UI_RequestMenuModeOn(g_idMenuRepair);
        g_bUnknown7D36F0 = false;
        UI_OpenEnchantmentMenu(g_pEnchantTile);
    }
    return true;
}
