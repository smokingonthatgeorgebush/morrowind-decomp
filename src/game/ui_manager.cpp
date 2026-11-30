// Menu management: finding menus on the main and help layers and bringing a
// menu to the front.
#include <game/debug.h>
#include <game/ui.h>

Element* UI_FindHelpLayerMenu(UI_ID id) {
    Element* pRoot = g_pUIHelpRoot;
    for (Element** pp = pRoot->m_vChildren.begin(); pp != pRoot->m_vChildren.end(); pp++) {
        if ((*pp)->m_id == id) return *pp;
    }
    return 0;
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

// Inlines UI_GetMenuOnTop.
void UI_MoveMenuToFront(Element* pElement) {
    Element* pMenu = pElement->GetTopLevelParent();
    if (UI_GetMenuOnTop() != pMenu) {
        if (pMenu->m_pParent) pMenu->FUN_00583300(pMenu->m_pParent, 0);
        else DebugTrace("@#$ MoveToTop: NO PARENT!!!");
        FUN_005958e0();
    }
}
