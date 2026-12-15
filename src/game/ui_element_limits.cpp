// Small Element accessors for the child offsets and the inherited limits.
#include <game/ui.h>

// NOT MATCHING YET (0x0058a750): the original tail-jumps to itself with the
// parent as `this` and reads the parent first; ours becomes a loop (45 bytes
// against 42). Tried a parent local, nested ifs and a ternary return.
int Element::GetUnknown104() {
    if (m_pParent && m_iUnknown104 == (int)0xFFFF80CD) return m_pParent->GetUnknown104();
    int iValue = m_iUnknown104;
    if (iValue < 0) iValue = 0x3FFFFFFF;
    return iValue;
}

// NOT MATCHING YET (0x0058a780): as GetUnknown104.
int Element::GetUnknown108() {
    if (m_pParent && m_iUnknown108 == (int)0xFFFF80CD) return m_pParent->GetUnknown108();
    int iValue = m_iUnknown108;
    if (iValue < 0) iValue = 0x3FFFFFFF;
    return iValue;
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
