// Equipping an item on the player from the inventory menu. Function names
// are MWSE's.
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuInventory;                     // 0x007d3988
bool __cdecl MenuInventory_OnUpdate(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005cadd0
bool UI_EquipInventoryTileToPlayer(InventoryTile* pTile, int iUnknown);   // 0x005ce130 (MWSE)
void UI_InventoryAddTile(int iUnknown, InventoryTile* pTile);              // 0x005cbcc0 (MWSE)
Element* FUN_00595a10(UI_ID id);                                           // 0x00595a10

// Redraws the inventory menu, its encumbrance bar and its title (the readied
// weapon's name, or the plain inventory title).
static inline void RefreshInventoryMenu() {
    g_bMenuInventoryUpdateRequested = true;
    MenuInventory_OnUpdate(UI_FindMenu(g_idMenuInventory), 0xFFFF8044, 0, 0, UI_FindMenu(g_idMenuInventory));
    UI_UpdateEncumbrance();
    const char* pcTitle;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    if (pPlayer->m_pReadiedWeapon) pcTitle = pPlayer->m_pReadiedWeapon->m_pObject->GetName();
    else pcTitle = (const char*)g_pWorldController->GetGameSettingValue(0x39A);
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->SetText(pcTitle);
        pMenu->PerformLayout(1);
    }
}

bool UI_EquipInventoryItemToPlayer(BaseObject* pItem, ItemData* pItemData) {   // 0x005d1190
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileExact(pItem, pItemData, 2);
    if (!pTile) {
        pTile = g_pWorldController->m_pInventoryData->FindTileExact(pItem, pItemData, 0x10);
        if (!pTile) return false;
    }
    bool bEquipped = UI_EquipInventoryTileToPlayer(pTile, 0);
    FUN_00595a10(0xFFFF8106);
    if (bEquipped) {
        Element* pElement = pTile->m_pElement;
        if (pElement) delete pElement;
        RefreshInventoryMenu();
        UI_InventoryAddTile(1, pTile);
        if (pItem->GetEnchantment()) UI_UpdateContainerContents(0);
        RefreshInventoryMenu();
    } else {
        Element* pHelp = FUN_00595a10(0xFFFF8106);
        if (pHelp) delete pHelp;
    }
    return bEquipped;
}
