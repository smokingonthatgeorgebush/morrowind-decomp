// Menu management (0x00595230-0x00595a3c): menu mode requests, finding and
// creating menus on the main and help layers, bringing a menu to the front.
#include <game/debug.h>
#include <game/ui.h>
#include <game/world_controller.h>

// Unnamed id/data globals used by the help-menu teardown (0x007D7B60..0x007D7C74).
extern Element* g_pHelpShownFor;   // 0x007d7c74: working name; the element the help menu is about
extern UI_ID g_idPartHelpMenu_main;
extern UI_ID g_idPartHelpMenu_last_x;
extern UI_ID g_idPartHelpMenu_last_y;
extern UI_ID g_idPartHelpMenu_brick;


// A zero id stands for the generic request id 0x80B4.
bool UI_RequestMenuModeOn(UI_ID idMenu) {
    if (!idMenu) idMenu = (UI_ID)0x80B4;
    g_pWorldController->m_pMenuController->m_idMenuModeRequest = idMenu;
    WorldController* pWC = g_pWorldController;
    if (!pWC->m_bFlagMenuMode) {
        pWC->m_bFlagEventMenuModeOn = true;
        return true;
    }
    return false;
}

// The menu id the callers pass is unused (MWSE declares no parameter).
bool UI_RequestMenuModeOff(UI_ID) {
    WorldController* pWC = g_pWorldController;
    if (pWC->m_bFlagMenuMode) {
        pWC->m_bFlagEventMenuModeOff = true;
        return true;
    }
    return false;
}

// The last visible menu of the main layer.
Element* UI_GetMenuOnTop() {
    Element* pRoot = g_pUIMainRoot;
    Element* pResult = 0;
    for (Element** pp = pRoot->m_vChildren.end(); pp != pRoot->m_vChildren.begin(); pp--) {
        if (pp[-1]->m_bVisible) {
            pResult = pp[-1];
            break;
        }
    }
    return pResult;
}

bool UI_IsMenuOnTop(UI_ID id) {
    Element* pTop = UI_GetMenuOnTop();
    if (!pTop) return false;
    return pTop->m_id == id;
}

bool UI_IsElementOnTop(Element* pMenu) {
    Element* pTop = UI_GetMenuOnTop();
    if (!pTop) return false;
    return pTop == pMenu;
}

Element* UI_FindMenu(UI_ID id) {
    if (g_pWorldController && g_pWorldController->m_pMenuController) {
        Element* pRoot = g_pUIMainRoot;
        for (Element** pp = pRoot->m_vChildren.begin(); pp != pRoot->m_vChildren.end(); pp++) {
            if ((*pp)->m_id == id) return *pp;
        }
    }
    return 0;
}

bool UI_IsMenuVisible(UI_ID id) {
    Element* pMenu = UI_FindMenu(id);
    return pMenu && pMenu->m_bVisible;
}

// Inlines UI_FindMenu and ignores the result.
Element* UI_CreateMenu(UI_ID id) {
    UI_FindMenu(id);
    Element* pMenu = g_pUIMainRoot->CreateChild();
    pMenu->SetMenuID(id);
    return pMenu;
}

// Inlines UI_GetMenuOnTop.
void UI_MoveMenuToFront(Element* pElement) {
    Element* pMenu = pElement->GetTopLevelParent();
    if (UI_GetMenuOnTop() != pMenu) {
        if (pMenu->m_pParent) pMenu->MoveToParent(pMenu->m_pParent, 0);
        else DebugTrace("@#$ MoveToTop: NO PARENT!!!");
        UpdateMenuFocus();
    }
}

// Working name: brings the element's top-level menu to the front of its parent.
void UI_BringMenuToFront(Element* pElement) {
    Element* pTop = pElement->GetTopLevelParent();
    pTop->MoveToParent(pTop->m_pParent, 0);
}

Element* UI_FindHelpLayerMenu(UI_ID id) {
    Element* pRoot = g_pUIHelpRoot;
    for (Element** pp = pRoot->m_vChildren.begin(); pp != pRoot->m_vChildren.end(); pp++) {
        if ((*pp)->m_id == id) return *pp;
    }
    return 0;
}

// Working name: raises the flag that clears the help menu on the next update.
void UI_RequestClearHelpMenu() {
    g_pWorldController->m_pMenuController->m_bFlagClearHelpMenu = true;
}

// The menu's own id globals live in its original translation unit (src/tu).
extern UI_ID g_idPartDragMenu_main;         // 0x007D7908
extern UI_ID g_idPartNonDragMenu_main;      // 0x007D7E50
extern UI_ID g_idPartScrollPane_outer_frame;   // 0x007D81C0

Element* UI_GetDragMenuMain(Element* pElement) {
    return pElement->FindChild(g_idPartDragMenu_main);
}

Element* UI_GetNonDragMenuMain(Element* pElement) {
    return pElement->FindChild(g_idPartNonDragMenu_main);
}

Element* UI_GetScrollPaneFrame(Element* pElement) {
    return pElement->FindChild(g_idPartScrollPane_outer_frame);
}

// Tear the help menu down: clear the request flag, find the 0x8105 menu,
// destroy its children and collapse it.
void UI_ClearAndHideHelpMenu() {
    g_pWorldController->m_pMenuController->m_bFlagClearHelpMenu = false;
    Element* pHelpRoot = g_pUIHelpRoot;
    g_pHelpShownFor = 0;
    Element* pMenu = 0;
    for (Element** pp = pHelpRoot->m_vChildren.begin(); pp != pHelpRoot->m_vChildren.end(); pp++) {
        if ((*pp)->m_id == (UI_ID)0x8105) {
            pMenu = *pp;
            break;
        }
    }
    if (!pMenu) return;
    if (!pMenu->m_bVisibleAtLastUpdate) return;
    Element* pChild = pMenu->FindChild(g_idPartHelpMenu_main);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTooltipReference = 0;
    if (!pChild) return;
    if (pChild->m_vChildren.begin() == pChild->m_vChildren.end()) return;
    pMenu->TimingUpdate();
    pChild->DestroyChildren();
    pMenu->SetVisible(false);
    PropertyValue kValue;
    kValue.m_iInteger = 0x7FFFFFFF;
    pMenu->SetProperty(g_idPartHelpMenu_last_x, kValue, 1);
    kValue.m_iInteger = 0x7FFFFFFF;
    pMenu->SetProperty(g_idPartHelpMenu_last_y, kValue, 1);
    kValue.m_iInteger = 0;
    pMenu->SetProperty(g_idPartHelpMenu_brick, kValue, 1);
    pMenu->PerformLayout(1);
}
