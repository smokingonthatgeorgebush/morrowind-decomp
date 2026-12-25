// Small handlers of the enchantment menu, the text input menu and the map
// and multiplayer menus.
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/item_data.h>

extern UI_ID g_idMenuEnchantment_SpellName;     // 0x007d36a0
extern UI_ID g_idMenuInput_text_input;          // 0x007d3724

bool UI_ActivateOption(Element* pInput, int iB, int iC, int iD, Element* pSource);
void UI_UpdateDetectMarkers(int iArg, Element* pMenu);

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
    UI_ActivateOption(pInput, iB, iC, iD, pInput);
    return false;
}

void UI_UpdateMapAndMultiMenus(int iArg) {
    UI_UpdateDetectMarkers(iArg, UI_FindMenu(g_idMenuMap));
    UI_UpdateDetectMarkers(iArg, UI_FindMenu(g_idMenuMulti));
}

bool IsSoulGem(BaseObject* pObject);   // 0x0049abe0

// Whether the object the inventory select menu filters on is one that holds a
// charge and the filter data carries one that is neither empty nor unset (-1).
bool UI_InventorySelectFilterHasCharge() {
    void* pObject = UI_GetInventorySelectFilterObject();
    ItemData* pItemData = (ItemData*)UI_GetInventorySelectFilterExtra();
    if (IsSoulGem((BaseObject*)pObject) && pItemData && pItemData->m_iSoul && pItemData->m_iSoul != (int)0xBF800000)
        return true;
    return false;
}

extern UI_ID g_idMenuLevelUp;                    // 0x007d4010

void __cdecl UI_OpenLevelUpMenu();   // 0x005da050

void UI_RefreshLevelUpMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuLevelUp);
    if (pMenu) {
        PropertyValue kNone;
        kNone.m_iInteger = (short)0x80BD;
        pMenu->SetProperty(UI_PROPERTY_Y_VISIBLE, kNone, 0x10);
    } else {
        UI_OpenLevelUpMenu();
    }
    UI_RequestMenuModeOn(g_idMenuLevelUp);
}

bool UI_IsNotEnchantmentOrIsInventory(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    if (pSource) {
        if (pSource->m_id != g_idMenuEnchantment) return true;
        if (pTarget == UI_FindMenu(g_idMenuInventory)) return true;
    }
    return false;
}
