// Bringing the cursor and the menus back after a cutscene-style hide (0x00596790).
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/global_variable.h>
#include <ni/NiNode.h>

void UI_ShowCursorAndRestoreMenus() {
    if (g_bCursorHidden) {
        if (!g_pWorldController->m_bCursorOff) g_pWorldController->m_pNodeCursor->SetAppCulled(false);
        g_bCursorHidden = false;
    }
    GlobalVariable* pState = g_pWorldController->m_pGvarCharGenState;
    if (!pState || pState->m_fValue != 0.0f) {
        for (Element** pp = g_pUIMainRoot->m_vChildren.begin(); pp != g_pUIMainRoot->m_vChildren.end(); pp++) {
            (*pp)->RestoreVisibility();
            (*pp)->PerformLayout(1);
        }
    }
}
