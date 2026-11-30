// UI element: properties (a std::map keyed by property id), children (a
// std::vector), reattaching and automatic sizing.
#include <game/ui.h>

// NOT MATCHING YET (0x00582a70): identical apart from this/esi and the
// map/edi being swapped.
void Element::RemoveProperty(Property eProperty) {
    std::map<Property, PropertyValue>::iterator it = m_mapProperties.find(eProperty);
    if (it != m_mapProperties.end()) m_mapProperties.erase(it);
}

void Element::DestroyChildren() {
    std::vector<Element*>::iterator it = m_vChildren.begin();
    while (it != m_vChildren.end()) {
        Element* pChild = *it;
        m_vChildren.erase(it);
        delete pChild;
    }
}

// NOT MATCHING YET (0x00582ad0): checked after RemoveProperty's register swap
// is understood.
short Element::GetPropertyType(Property eProperty) {
    char cType = 0;
    std::map<Property, PropertyValue>::iterator it = m_mapProperties.find(eProperty);
    if (it != m_mapProperties.end()) return (char)(it->second.m_ucType & 0x7F);
    return cType;
}

void Element::ReattachToParent(Element* pParent) {
    m_pParent = pParent;
    for (Element** pp = pParent->m_vChildren.begin(); pp != pParent->m_vChildren.end(); ) {
        if (*pp++ == this) return;
    }
    pParent->FUN_0057b740(this, 0);
}

void Element::SetAutoWidth(bool bAuto) {
    m_bFlagAutoWidth = bAuto;
    if (bAuto && m_iChildOffsetX != 0x7FFFFFFF) {
        if (m_iChildOffsetX) {
            m_bFlagPosChanged = true;
            m_bFlagVisibilityChanged = true;
        }
        m_iChildOffsetX = 0;
    }
}

void Element::SetAutoHeight(bool bAuto) {
    m_bFlagAutoHeight = bAuto;
    if (bAuto && m_iChildOffsetY != 0x7FFFFFFF) {
        m_bFlagPosChanged = true;
        m_bFlagVisibilityChanged = true;
        m_iChildOffsetY = 0x7FFFFFFF;
        m_bFlagAutoHeight = false;
    }
}
