// Opens the enchantment menu, optionally with a tile to put in it.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuEnchantment;               // 0x007d36bc

void UI_BuildEnchantmentMenu(Element* pMenu);   // 0x005c18d0
void LoadMenuPosition(Element* pMenu, int iUnknown);
void UI_SelectInventoryTile(InventoryTile* pTile, int iA, Element* pElement);   // 0x005cbae0
void UI_UpdateEnchantmentMenu(int iA, int iB, int iC, int iD, int iE);            // 0x005c5bc0

void UI_OpenEnchantmentMenu(InventoryTile* pTile) {
    Element* pMenu = UI_FindMenu(g_idMenuEnchantment);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuEnchantment);
        UI_BuildEnchantmentMenu(pMenu);
    }
    LoadMenuPosition(pMenu, 0);
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    if (pTile) {
        UI_SelectInventoryTile(pTile, 1, pTile->m_pElement);
        UI_UpdateEnchantmentMenu((int)pMenu, 0, 0, 0, (int)pMenu);
    }
    UI_ShowInventoryFor(0, 0xFFFF80C5, 0, 0, 0);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
