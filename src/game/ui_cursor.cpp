// Hiding the cursor and the menus.
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

void HideCursor() {
    if (g_pWorldController && g_pWorldController->m_pNodeCursor && !g_pWorldController->m_pNodeCursor->GetAppCulled()) {
        g_bCursorHidden = true;
        g_pWorldController->m_pNodeCursor->SetAppCulled(true);
    }
    for (Element** pp = g_pUIMainRoot->m_vChildren.begin(); pp != g_pUIMainRoot->m_vChildren.end(); pp++) {
        (*pp)->SetVisibleUnlessTrue(false);
        (*pp)->PerformLayout(1);
    }
    Element* pHelpMenu = 0;
    for (Element** pp2 = g_pUIHelpRoot->m_vChildren.begin(); pp2 != g_pUIHelpRoot->m_vChildren.end(); pp2++) {
        if ((*pp2)->m_id == UI_ID_HELP_MENU) {
            pHelpMenu = *pp2;
            break;
        }
    }
    if (pHelpMenu) pHelpMenu->HideWithEvent(true);
}
