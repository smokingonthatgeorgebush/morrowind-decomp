// The help menu's lifespan (0x00595dc0).
#include <game/ui.h>

void UI_ExpireHelpMenu() {
    Element* pRoot = g_pUIHelpRoot;
    Element* pMenu = 0;
    for (Element** pp = pRoot->m_vChildren.begin(); pp != pRoot->m_vChildren.end(); pp++) {
        if ((*pp)->m_id == UI_ID_HELP_MENU) {
            pMenu = *pp;
            break;
        }
    }
    if (pMenu && !pMenu->m_bVisibleAtLastUpdate && !pMenu->m_bVisible) {
        PropertyValue kZero;
        kZero.m_iInteger = 0;
        pMenu->SetProperty(g_idPartHelpMenu_lifespan, kZero, 1);
    }
}

void UI_HideHelpMenu() {
    Element* pRoot = g_pUIHelpRoot;
    Element* pMenu = 0;
    for (Element** pp = pRoot->m_vChildren.begin(); pp != pRoot->m_vChildren.end(); pp++) {
        if ((*pp)->m_id == (UI_ID)0x8106) {
            pMenu = *pp;
            break;
        }
    }
    if (pMenu) {
        pMenu->SetVisible(false);
        pMenu->PerformLayout(1);
    }
}
