// Moving the menu focus to the topmost visible menu.
#include <game/ui.h>
#include <game/world_controller.h>

void __cdecl UI_ClearHelpMenu();                    // 0x00595e30: working name
class UI_EventQueue {
public:
    void ProcessPendingEvent();                     // 0x0058f060: working name
};

static inline void UI_SendMenuEvent(Element* pMenu, Property eEvent) {
    typedef void (__cdecl* Handler)(Element*, Property, int, int, Element*);
    Handler pfnHandler = (Handler)pMenu->GetProperty(eEvent, 0x20, 0, 0).m_pPointer;
    if (pfnHandler) {
        pfnHandler(pMenu, eEvent, 0, 0, pMenu);
    }
}

// NOT MATCHING YET (0x005958e0): the original keeps the root in edx and the world
// controller in ebx and saves the menu controller to the stack before the loop (299
// bytes against about 265). Declaration orders and loop helpers did not change it.
void UpdateMenuFocus() {   // 0x005958e0
    Element* pRoot = g_pUIMainRoot;
    MenuController* pController = g_pWorldController->m_pMenuController;
    Element* pFront = pController->m_pMenuAtFront;
    Element* pTop = 0;
    if (g_pWorldController->m_bFlagMenuMode) {
        for (Element** it = pRoot->m_vChildren.end(); it != pRoot->m_vChildren.begin(); --it) {
            if (it[-1]->m_bVisible) {
                pTop = it[-1];
                break;
            }
        }
    }
    if (pFront != pRoot) {
        if (pFront == pTop) {
            g_pWorldController->m_pMenuController->m_pMenuAtFront = pTop;
            return;
        }
        if (pFront) {
            MenuInputController* pInput = pController->m_pMenuInputController;
            if (pInput->m_pPointerMoveEventSource) {
                pInput->SetPendingEvent(7, 0, 0, (int)pInput->m_pPointerMoveEventSource);
                ((UI_EventQueue*)pInput)->ProcessPendingEvent();
            }
            UI_SendMenuEvent(pFront, UI_PROPERTY_LEAVE_FRONT);
        }
    }
    if (pTop) {
        UI_ClearHelpMenu();
        UI_SendMenuEvent(pTop, UI_PROPERTY_BECOME_FRONT);
        g_pWorldController->m_pMenuController->m_pMenuAtFront = pTop;
    } else {
        g_pWorldController->m_pMenuController->m_pMenuAtFront = 0;
    }
}
