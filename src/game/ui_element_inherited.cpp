// Element values that UI_PROPERTY_INHERIT passes up to the parent. Working names.
#include <stdlib.h>
#include <game/ui.h>

int Element::GetInheritedWidth() {
    return (m_pParent && m_iWidth == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetInheritedWidth()
        : abs(m_iWidth);
}

int Element::GetInheritedHeight() {
    return (m_pParent && m_iHeight == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetInheritedHeight()
        : abs(m_iHeight);
}

int Element::GetUnknown0FC() {
    return (m_pParent && m_iUnknown0FC == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetUnknown0FC()
        : m_iUnknown0FC;
}

int Element::GetUnknown100() {
    return (m_pParent && m_iUnknown100 == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetUnknown100()
        : m_iUnknown100;
}

int Element::GetUnknown10C() {
    return (m_pParent && m_iUnknown10C == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetUnknown10C()
        : m_iUnknown10C;
}

int Element::GetUnknown110() {
    return (m_pParent && m_iUnknown110 == (int)UI_PROPERTY_INHERIT) ? m_pParent->GetUnknown110()
        : m_iUnknown110;
}
