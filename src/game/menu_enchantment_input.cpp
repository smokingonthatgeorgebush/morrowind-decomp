// Small handlers of the enchantment menu, the text input menu and the map
// and multiplayer menus.
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/item_data.h>

extern UI_ID g_idMenuEnchantment;               // 0x007d36bc
extern UI_ID g_idMenuEnchantment_SpellName;     // 0x007d36a0
extern UI_ID g_idMenuInput_text_input;          // 0x007d3724
extern UI_ID g_idMenuMap;                       // 0x007d45f2
extern UI_ID g_idMenuMulti;                     // 0x007d4ab0

void FUN_00645090(Element* pInput, int iB, int iC, int iD, Element* pSource);
void FUN_005ecac0(int iArg, Element* pMenu);

// Gives the spell name field the text input focus.
bool UI_EnchantmentFocusSpellName() {
    Element* pMenu = UI_FindMenu(g_idMenuEnchantment);
    Element* pField = pMenu->FindChild(g_idMenuEnchantment_SpellName);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pField;
    return true;
}

bool UI_InputMenuTextEvent(Element* pOwner, int iB, int iC, int iD) {
    Element* pTop = pOwner->GetTopLevelParent();
    Element* pInput = pTop->FindChild(g_idMenuInput_text_input);
    FUN_00645090(pInput, iB, iC, iD, pInput);
    return false;
}

void UI_UpdateMapAndMultiMenus(int iArg) {
    FUN_005ecac0(iArg, UI_FindMenu(g_idMenuMap));
    FUN_005ecac0(iArg, UI_FindMenu(g_idMenuMulti));
}

bool FUN_0049abe0(void* pObject);

// Whether the object the inventory select menu filters on is one that holds a
// charge and the filter data carries one that is neither empty nor unset (-1).
bool UI_InventorySelectFilterHasCharge() {
    void* pObject = UI_GetInventorySelectFilterObject();
    ItemData* pItemData = (ItemData*)UI_GetInventorySelectFilterExtra();
    if (FUN_0049abe0(pObject) && pItemData && pItemData->m_iSoul && pItemData->m_iSoul != (int)0xBF800000)
        return true;
    return false;
}

extern UI_ID g_idMenuLevelUp;                    // 0x007d4010

void FUN_005da050();
void FUN_00595230(UI_ID id);

void UI_RefreshLevelUpMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuLevelUp);
    if (pMenu) {
        PropertyValue kNone;
        kNone.m_iInteger = (short)0x80BD;
        pMenu->SetProperty((Property)0xFFFF801C, kNone, 0x10);
    } else {
        FUN_005da050();
    }
    FUN_00595230(g_idMenuLevelUp);
}

// NOT MATCHING YET (0x005c6240): a check that an element is not the enchantment
// menu, or is the inventory menu (id compared against g_idMenuEnchantment, then
// the element against UI_FindMenu(g_idMenuInventory)). The original reloads its
// argument from the stack after the lookup (56 bytes, no saved register); the
// shapes tried compile to 52 bytes (`pElement &&` with `||`, nested ifs) or 59
// bytes (`?:` with early return), all keeping the argument in esi.
