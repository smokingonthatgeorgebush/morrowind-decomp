// Small menu handlers that forward to other menu routines.
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/inventory_data.h>

extern UI_ID g_idMenuSwimFillBar;               // 0x007d71d0

void UI_RefreshSkillsMenu();                            // 0x0061db40
void UI_ApplyClassInput(int iA, int iB, int iC, int iD, int iE);   // 0x005c7fc0
void UI_UpdateEnchantmentMenu(int iA, int iB, int iC, int iD, int iE);   // 0x005c5bc0
void UI_SelectInventoryTile(InventoryTile* pTile, int iA, Element* pElement);   // 0x005cbae0
void UI_SetSkillsMenuContents(int iSkills, int iType);

bool UI_QuickMenuAssignSelected() {
    void* pObject = UI_GetInventorySelectObject();
    void* pExtra = UI_GetInventorySelectExtra();
    UI_QuickMenuSetSlot(1, pObject, pExtra, 0);
    return true;
}

bool UI_ShowSkillsFromEvent(int iA, int iB, int iC, int iD, int iE) {
    if (iA) {
        UI_RefreshSkillsMenu();
        UI_SetSkillsMenuContents(iE, 1);
    }
    return true;
}

void UI_CloseSwimFillBar() {
    Element* pMenu = UI_FindHelpLayerMenu(g_idMenuSwimFillBar);
    if (pMenu) delete pMenu;
}

bool UI_ApplyClassInputEvent(int iA, int iB, int iC, int iD, int iE) {
    UI_ApplyClassInput(iA, iB, iC, iD, iE);
    return true;
}

bool UI_InventorySelectToTile(int iA, int iB, int iC, int iD, int iE) {
    void* pObject = UI_GetInventorySelectObject();
    int iCount = UI_GetInventorySelectCount();
    ItemData* pExtra = (ItemData*)UI_GetInventorySelectExtra();
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem((BaseObject*)pObject, pExtra, 2);
    if (pTile) {
        UI_SelectInventoryTile(pTile, iCount, pTile->m_pElement);
        UI_UpdateEnchantmentMenu(iA, iB, iC, iD, iE);
    }
    return true;
}
