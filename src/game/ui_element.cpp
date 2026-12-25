#undef _MT   // the game's std::map code takes no lock (docs/vc6-idioms.md)
// UI elements (0x00578820-0x00587050): children (a std::vector), properties
// (a std::map keyed by property id), reattaching, automatic sizing, lookup and
// scene-graph updates.
#include <time.h>
#include <game/debug.h>
#include <game/ui.h>

void Element::DestroyChildren() {
    std::vector<Element*>::iterator it = m_vChildren.begin();
    while (it != m_vChildren.end()) {
        Element* pChild = *it;
        m_vChildren.erase(it);
        delete pChild;
    }
}

void Element::ReattachToParent(Element* pParent) {
    m_pParent = pParent;
    for (Element** pp = pParent->m_vChildren.begin(); pp != pParent->m_vChildren.end(); ) {
        if (*pp++ == this) return;
    }
    pParent->AttachChild(this, 0);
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

// NOT MATCHING YET (0x00582a70): identical apart from this/esi and the
// map/edi being swapped. With the lock gone (#undef _MT) this is the only
// difference left. Tried: early return, late declaration of the iterator,
// the end iterator first, a map pointer and reference (81 bytes), a copy of
// the key (94) and a two-iterator erase (87).
void Element::RemoveProperty(Property eProperty) {
    std::map<Property, PropertyEntry>::iterator it = m_mapProperties.find(eProperty);
    if (it != m_mapProperties.end()) m_mapProperties.erase(it);
}

short Element::GetPropertyType(Property eProperty) {
    char cType = 0;
    std::map<Property, PropertyEntry>::iterator it = m_mapProperties.find(eProperty);
    if (it != m_mapProperties.end()) cType = it->second.m_ucType & 0x7F;
    return cType;
}

Element* Element::CreateChild() {
    Element* pChild = AllocateChild();
    AttachChild(pChild, 0);
    pChild->m_iUpdateReqTimestamp = clock();
    return pChild;
}

// Registered ids are negative; FindChild accepts either sign, negates its own
// parameter and recurses with the positive id.
Element* Element::FindChild(UI_ID id) {
    if (!this || m_cTag == 'x') return 0;
    if (m_cTag != 'X') ReportError("Menu Error: Bad memory pointer.");
    UI_ID idPositive = id;
    if (id < 0) idPositive = -idPositive;
    else id = -id;
    if (m_id == id) return this;
    for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); pp++) {
        Element* pChild = *pp;
        if (pChild->m_id == id) return pChild;
        Element* pFound = pChild->FindChild(idPositive);
        if (pFound && pFound->m_id == id) return pFound;
    }
    return 0;
}

// The topmost ancestor below the main or help root.
Element* Element::GetTopLevelParent() {
    Element* p = this;
    while (p && p->m_pParent && p->m_pParent != g_pUIMainRoot && p->m_pParent != g_pUIHelpRoot) p = p->m_pParent;
    return p;
}

void Element::UpdateLayoutContent() {
    int iType = m_iContentType;
    if (iType == UI_PROPERTY_MODEL) {
        UpdateModelContent();
        ReattachChildNodes(this);
    } else if (iType == UI_PROPERTY_TEXT) {
        UpdateTextContent(0);
        ReattachChildNodes(this);
    } else if (iType == UI_PROPERTY_IMAGE) {
        UpdateImageContent();
        ReattachChildNodes(this);
    } else if (iType == UI_PROPERTY_RECT) {
        UpdateRectContent();
        ReattachChildNodes(this);
    }
    m_bFlagContentChanged = false;
}

void Element::TimingUpdate() { m_iUpdateReqTimestamp = clock(); }

void Element::SetVisibleUnlessTrue(bool bVisible) {
    if (bVisible != true && m_bVisible != bVisible) {
        m_bVisible = bVisible;
        m_bFlagVisibilityChanged = true;
    }
}

// Puts back the visibility the element had at the last update.
void Element::RestoreVisibility() {
    if (m_bVisible != m_bVisibleAtLastUpdate) {
        m_bVisible = m_bVisibleAtLastUpdate;
        m_bFlagVisibilityChanged = true;
    }
}

// A menu is laid out at once (unless already waiting for an update); an
// element inside one marks its menu for an update.
void Element::SetVisible(bool bVisible) {
    if (this == GetTopLevelParent() && (m_bVisibleAtLastUpdate != bVisible || m_bVisible != bVisible)) {
        bool bWaiting = m_iUpdateReqTimestamp != 0;
        TimingUpdate();
        m_bVisibleAtLastUpdate = bVisible;
        m_bVisible = bVisible;
        m_bFlagVisibilityChanged = true;
        if (!bWaiting) PerformLayout(1);
        return;
    }
    if (m_bVisibleAtLastUpdate != bVisible || m_bVisible != bVisible) {
        if (GetTopLevelParent()->m_iUpdateReqTimestamp == 0) GetTopLevelParent()->TimingUpdate();
        m_bVisibleAtLastUpdate = bVisible;
        m_bVisible = bVisible;
        m_bFlagVisibilityChanged = true;
    }
}

void Element::ShowWithEvent(bool bFireEvent) {
    Element* pMenu = GetTopLevelParent();
    bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    if (bFireEvent) {
        UIEventCallback pfnEvent = (UIEventCallback)GetProperty(UI_PROPERTY_SHOW, 0x20, 0, 0).m_pPointer;
        if (pfnEvent) pfnEvent(this, UI_PROPERTY_SHOW, 0, 0, this);
    }
    SetVisible(true);
    if (!bWaiting) pMenu->PerformLayout(1);
}

void Element::HideWithEvent(bool bFireEvent) {
    Element* pMenu = GetTopLevelParent();
    bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    if (bFireEvent) {
        UIEventCallback pfnEvent = (UIEventCallback)GetProperty(UI_PROPERTY_HIDE, 0x20, 0, 0).m_pPointer;
        if (pfnEvent) pfnEvent(this, UI_PROPERTY_HIDE, 0, 0, this);
        SetVisible(false);
    } else {
        SetVisible(false);
    }
    if (!bWaiting) pMenu->PerformLayout(1);
}

void Element::SetUnknown15C(void* pUnknown) {
    m_pUnknown15C = pUnknown;
    m_bFlagContentChanged = true;
}

const char* Element::GetText() {
    if (GetProperty(UI_PROPERTY_TEXT_INHERIT, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE) {
        for (Element* p = this; p && p != g_pUIMainRoot && p != g_pUIHelpRoot; p = p->m_pParent) {
            if (p->m_strRawText != g_acEmptyText) return p->m_strRawText.c_str();
        }
        return g_pUIMainRoot->m_strRawText.c_str();
    }
    return m_strRawText.c_str();
}

void Element::UpdateSceneGraph() {
    if (m_bVisible) {
        if (m_bFlagPosChanged) UpdateScreenPosition();
        if (m_pSceneNode) UpdateElementSceneNode();
        for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); ) (*pp++)->UpdateSceneGraph();
        m_bFlagPosChanged = false;
        m_bFlagSizeChanged = false;
        m_bFlagVisibilityChanged = false;
    }
}

void Element::ReaddToParent() {
    Element* pParent = m_pParent;
    if (pParent) {
        pParent->RemoveChild(this);
        pParent->AttachChild(this, 0);
    }
}
