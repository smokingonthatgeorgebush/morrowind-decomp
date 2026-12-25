// Element lookup by the UI_PROPERTY_IS_PART property (the tag the menus' child ids are stored in).
#include <game/ui.h>

Element* Element::FindChildByTag58(UI_ID id) {
    UI_ID idPositive = id;
    if (id < 0) idPositive = -idPositive;
    else id = -id;
    if (GetProperty(UI_PROPERTY_IS_PART, 0x10, 0, 0).m_eProperty == id) return this;
    for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); pp++) {
        Element* pChild = *pp;
        if (pChild->GetProperty(UI_PROPERTY_IS_PART, 0x10, 0, 0).m_eProperty == id) return pChild;
        Element* pFound = pChild->FindChildByTag58(idPositive);
        if (pFound && pFound->GetProperty(UI_PROPERTY_IS_PART, 0x10, 0, 0).m_eProperty == id) return pFound;
    }
    return 0;
}

Element* Element::FindChildAfterTag58(UI_ID id, Element** ppSkipUntil) {
    UI_ID idPositive = id;
    if (id < 0) idPositive = -idPositive;
    else id = -id;
    if (GetProperty(UI_PROPERTY_IS_PART, 0x10, 0, 0).m_eProperty == id && !*ppSkipUntil) return this;
    for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); pp++) {
        Element* pChild = *pp;
        if (pChild->GetProperty(UI_PROPERTY_IS_PART, 0x10, 0, 0).m_eProperty == id && !*ppSkipUntil) return pChild;
        Element* pFound = pChild->FindChildAfterTag58(idPositive, ppSkipUntil);
        if (pFound && pFound->GetProperty(UI_PROPERTY_IS_PART, 0x10, 0, 0).m_eProperty == id && !*ppSkipUntil) return pFound;
        if (*ppSkipUntil == pChild) *ppSkipUntil = 0;
    }
    return 0;
}
