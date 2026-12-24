// The quantity menu (MenuQuantity: how many of a stack to move) and the
// question-answer menu's close helper.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuQuantity;              // 0x007d5280
extern UI_ID g_idMenuQuantity_iamount;      // 0x007d52ec
extern UI_ID g_idMenuQuestionAnswer;        // 0x007d5570

void __cdecl UI_AskClassQuestion(int iQuestion);    // 0x006049c0: working name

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

int UI_GetQuantityAmount() {
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    if (!pMenu) return 0;
    PropertyKey kKey = *(PropertyKey*)&g_idMenuQuantity_iamount;
    return pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

void UI_CloseQuestionAnswerMenu() {
    UI_AskClassQuestion(1);
    UI_RequestMenuModeOn(g_idMenuQuestionAnswer);
}

void UI_QuantityMenuOk(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);

// Runs the amount update when the third argument is 0x20, then refreshes input.
bool UI_QuantityEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    if (iData0 == 0x20) {
        UI_QuantityMenuOk(pOwner, iEvent, 0x20, iData1, pSource);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    }
    return true;
}

// The four main menus (stats, inventory, magic, map) share one routine that
// takes the menu id and the menu; each of these wrappers feeds it its own.
void UI_MainMenuPaneEvent(int iA, PropertyKey kMenuId, int iC, int iD, Element* pMenu);   // 0x005f58b0: working name

void UI_StatMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    PropertyKey kId;
    kId.m_id = g_idMenuStat;
    UI_MainMenuPaneEvent(iA, kId, iC, iD, pMenu);
}

void UI_InventoryMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    PropertyKey kId;
    kId.m_id = g_idMenuInventory;
    UI_MainMenuPaneEvent(iA, kId, iC, iD, pMenu);
}

void UI_MagicMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    PropertyKey kId;
    kId.m_id = g_idMenuMagic;
    UI_MainMenuPaneEvent(iA, kId, iC, iD, pMenu);
}

void UI_MapMenuPaneEvent(int iA, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    PropertyKey kId;
    kId.m_id = g_idMenuMap;
    UI_MainMenuPaneEvent(iA, kId, iC, iD, pMenu);
}
