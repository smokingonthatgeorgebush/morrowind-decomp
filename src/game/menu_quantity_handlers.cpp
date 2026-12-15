// The quantity menu (MenuQuantity: how many of a stack to move) and the
// question-answer menu's close helper.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuQuantity;              // 0x007d5280
extern UI_ID g_idMenuQuantity_iamount;      // 0x007d52ec
extern UI_ID g_idMenuQuestionAnswer;        // 0x007d5570

void FUN_006049c0(int iUnknown);
void FUN_00595230(UI_ID id);

bool UI_CloseQuantityMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    if (pMenu) delete pMenu;
    return true;
}

// Resets the amount to zero and closes the menu.
bool UI_CancelQuantityMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    PropertyValue kZero;
    kZero.m_iInteger = 0;
    pMenu->SetProperty(g_idMenuQuantity_iamount, kZero, 1);
    pMenu = UI_FindMenu(g_idMenuQuantity);
    if (pMenu) delete pMenu;
    return true;
}

// NOT MATCHING YET (0x00603ac0): only the register of the result-slot pointer
// differs (`lea edx,[esp+0x10]` where the original has `lea ecx`). Tried the
// PropertyKey and int overloads, a value local and a single-return shape.
int UI_GetQuantityAmount() {
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    if (!pMenu) return 0;
    return pMenu->GetProperty(*(int*)&g_idMenuQuantity_iamount, 1, 0, 0).m_iInteger;
}

void UI_CloseQuestionAnswerMenu() {
    FUN_006049c0(1);
    FUN_00595230(g_idMenuQuestionAnswer);
}

void FUN_006037c0(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);

// Runs the amount update when the third argument is 0x20, then refreshes input.
bool UI_QuantityEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    if (iData0 == 0x20) {
        FUN_006037c0(pOwner, iEvent, 0x20, iData1, pSource);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FUN_0058e9c0();
    }
    return true;
}

// The four main menus (stats, inventory, magic, map) share one routine that
// takes the menu id and the menu; each of these wrappers feeds it its own.
void FUN_005f58b0(int iA, PropertyKey kMenuId, int iC, int iD, Element* pMenu);

void UI_StatMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    PropertyKey kId;
    kId.m_id = g_idMenuStat;
    FUN_005f58b0(iA, kId, iC, iD, pMenu);
}

void UI_InventoryMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    PropertyKey kId;
    kId.m_id = g_idMenuInventory;
    FUN_005f58b0(iA, kId, iC, iD, pMenu);
}

void UI_MagicMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    PropertyKey kId;
    kId.m_id = g_idMenuMagic;
    FUN_005f58b0(iA, kId, iC, iD, pMenu);
}

void UI_MapMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    PropertyKey kId;
    kId.m_id = g_idMenuMap;
    FUN_005f58b0(iA, kId, iC, iD, pMenu);
}
