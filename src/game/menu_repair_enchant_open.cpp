// Opens the repair or the enchantment menu depending on the current mode.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuRepair;                    // 0x007d596c
extern InventoryTile* g_pEnchantTile;           // 0x007d3b68
extern bool g_bUnknown7D36F0;                   // 0x007d36f0

int FUN_005f2160();                             // 0x005f2160
void FUN_0060d580(InventoryTile* pTile);        // 0x0060d580
void UI_OpenEnchantmentMenu(InventoryTile* pTile);   // 0x005c2990

bool UI_OpenRepairOrEnchant() {
    if (FUN_005f2160() == 0) {
        if (!UI_FindMenu(g_idMenuRepair)) {
            if (!g_pWorldController->m_bFlagMenuMode) UI_RequestMenuModeOn(g_idMenuRepair);
            FUN_0060d580(g_pEnchantTile);
        }
    } else if (FUN_005f2160() != 0) {
        if (!g_pWorldController->m_bFlagMenuMode) UI_RequestMenuModeOn(g_idMenuRepair);
        g_bUnknown7D36F0 = false;
        UI_OpenEnchantmentMenu(g_pEnchantTile);
    }
    return true;
}
