// MenuInputController: finds the topmost visible element under a point.
#include <game/ui.h>

Element* MenuInputController::FindTopElementAt(Element* pParent, int iX, int iY) {
    for (Element** pp = pParent->m_vChildren.end(); pp != pParent->m_vChildren.begin(); --pp) {
        Element* pChild = *(pp - 1);
        if (pChild->m_bVisible) {
            Element* pFound = FindTopElementAt(pChild, iX, iY);
            if (pFound) return pFound;
        }
        if (pChild->m_bVisible && pChild->m_bFlagConsumeMouseEvents && pChild->CheckMouseEventInElement(iX, iY)) return pChild;
    }
    return 0;
}
