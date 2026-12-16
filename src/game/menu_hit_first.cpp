// Finds the first visible element (searching children first) that contains a point.
#include <game/ui.h>

Element* UI_FindFirstElementAt(Element* pParent, int iX, int iY) {
    Element** pp = pParent->m_vChildren.begin();
    Element** ppEnd = pParent->m_vChildren.end();
    for (; pp != ppEnd; ++pp) {
        Element* pChild = *pp;
        if (pChild->m_bVisible) {
            Element* pFound = UI_FindFirstElementAt(pChild, iX, iY);
            if (pFound) return pFound;
        }
        if (pChild->m_bVisible && pChild->CheckMouseEventInElement(iX, iY)) return pChild;
    }
    return 0;
}
