// Small Element accessors for the child offsets and the inherited limits.
#include <game/ui.h>

int Element::GetUnknown104() {
    return (m_pParent && m_iUnknown104 == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetUnknown104()
        : (m_iUnknown104 < 0 ? 0x3FFFFFFF : m_iUnknown104);
}

int Element::GetUnknown108() {
    return (m_pParent && m_iUnknown108 == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetUnknown108()
        : (m_iUnknown108 < 0 ? 0x3FFFFFFF : m_iUnknown108);
}

void Element::SetChildOffsetX(int iValue) {
    if (m_iChildOffsetX != iValue) {
        m_bFlagPosChanged = true;
        m_bFlagVisibilityChanged = true;
    }
    m_iChildOffsetX = iValue;
    if (iValue) m_bFlagAutoWidth = false;
}

void Element::SetChildOffsetY(int iValue) {
    if (m_iChildOffsetY != iValue) {
        m_bFlagPosChanged = true;
        m_bFlagVisibilityChanged = true;
    }
    m_iChildOffsetY = iValue;
    if (iValue) m_bFlagAutoHeight = false;
}

void Element::SetPositionX(int iValue) {
    if (m_iPositionX != iValue) m_bFlagPosChanged = true;
    m_iUnknown094 += iValue - m_iPositionX;
    m_iPositionX = iValue;
}

void Element::SetPositionY(int iValue) {
    if (m_iPositionY != iValue) m_bFlagPosChanged = true;
    m_iUnknown098 += iValue - m_iPositionY;
    m_iPositionY = iValue;
}

void Element::MoveTowardsFront(int iUnused) {
    Element* pParent = m_pParent;
    if (pParent) {
        for (unsigned int i = 1; i < pParent->m_vChildren.size(); ++i) {
            if (pParent->m_vChildren[i] == this) {
                Element* pPrevious = pParent->m_vChildren[i - 1];
                pParent->m_vChildren[i - 1] = this;
                pParent->m_vChildren[i] = pPrevious;
            }
        }
    }
}
