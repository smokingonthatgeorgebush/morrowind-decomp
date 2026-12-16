// Element lookup by id that can resume after a previously found element.
#include <game/ui.h>

Element* Element::FindChildAfter(UI_ID id, Element** ppSkipUntil) {
    UI_ID idPositive = id;
    if (id < 0) idPositive = -idPositive;
    else id = -id;
    if (m_id == id && !*ppSkipUntil) return this;
    for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); pp++) {
        Element* pChild = *pp;
        if (pChild->m_id == id && !*ppSkipUntil) return pChild;
        Element* pFound = pChild->FindChildAfter(idPositive, ppSkipUntil);
        if (pFound && pFound->m_id == id && !*ppSkipUntil) return pFound;
        if (*ppSkipUntil == pChild) *ppSkipUntil = 0;
    }
    return 0;
}
