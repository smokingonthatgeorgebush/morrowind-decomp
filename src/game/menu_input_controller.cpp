// The menu input controller: keyboard repeat and mouse hit-testing.
#include <game/input_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

void MenuInputController::FlushBufferedTextEvents() {
    g_pWorldController->m_pInputController->FlushKeyboardInput();
    m_iRepeatKeyCode = 0;
}

// NOT MATCHING YET (0x0058ede0): 3 bytes; the original reads the first
// visibility flag into al (we use cl), so it reloads the parent before looping.
// Tried: the flag in a bool local, a nested if for the second test, and a
// `continue` on the invisible case; all give the same 3-byte difference.
Element* MenuInputController::CheckMouseEventInChildren(Element* pParent, int iX, int iY) {
    for (Element** pp = pParent->m_vChildren.end(); pp != pParent->m_vChildren.begin(); pp--) {
        Element* pChild = pp[-1];
        if (pChild->m_bVisible) {
            Element* pHit = CheckMouseEventInChildren(pChild, iX, iY);
            if (pHit) return pHit;
            if (pChild->m_bVisible && pChild->m_bFlagConsumeMouseEvents && pChild->CheckMouseEventInElement(iX, iY)) return pChild;
        }
    }
    return 0;
}
