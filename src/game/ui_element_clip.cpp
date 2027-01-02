// The clipping rectangle of a UI element, and whether the mouse is in it.
#include <limits.h>
#include <game/ui_element_layout.h>

static inline void Clamp(int& iValue, int iMin, int iMax) {
    if (iValue < iMin) iValue = iMin;
    if (iValue > iMax) iValue = iMax;
}

// A getter takes the value before a call later in the same expression; the plain
// member is read after it.
static inline int GetPositionX(const Element* pElement) { return pElement->m_iPositionX; }
static inline int GetPositionY(const Element* pElement) { return pElement->m_iPositionY; }
static inline int GetClipMinX(const Element* pElement) { return pElement->m_iClipMinX; }
static inline int GetClipMaxX(const Element* pElement) { return pElement->m_iClipMaxX; }
static inline int GetClipMinY(const Element* pElement) { return pElement->m_iClipMinY; }
static inline int GetClipMaxY(const Element* pElement) { return pElement->m_iClipMaxY; }

// The part of the element that can be seen, inside its parent's own; the
// children are clipped to what the padding leaves of it. The branch for an
// element without a parent never runs: the function has returned by then.
void Element::UpdateClipRect() {   // 0x00586c80
    if (!m_bVisible || !m_pParent) return;
    Element* pParent = m_pParent;
    int iLeft = m_iAbsoluteX;
    int iTop = m_iAbsoluteY;
    int iClipMinX = GetClipMinX(pParent);
    int iClipMaxX = GetClipMaxX(pParent);
    int iClipMinY = GetClipMinY(pParent);
    int iClipMaxY = GetClipMaxY(pParent);
    int iMinX, iMaxX, iMinY, iMaxY;
    if (!pParent) {
        iMinX = GetPositionX(this);
        iMaxX = GetPositionX(this) + GetResolvedWidth();
        iMinY = GetPositionY(this) - GetResolvedHeight();
        iMaxY = GetPositionY(this);
    } else {
        iMinX = iLeft;
        iMaxX = iLeft + GetResolvedWidth();
        iMinY = iTop - GetResolvedHeight();
        iMaxY = iTop;
        Clamp(iMinX, iClipMinX, iClipMaxX);
        Clamp(iMinY, iClipMinY, iClipMaxY);
        Clamp(iMaxX, iClipMinX, iClipMaxX);
        Clamp(iMaxY, iClipMinY, iClipMaxY);
        if (iLeft != iMinX || m_iNodeMaxX - m_iNodeMinX + iLeft != iMaxX
            || m_iNodeMinY - m_iNodeMaxY + iTop != iMinY || iTop != iMaxY) m_bFlagVisibilityChanged = true;
        iMinX = iLeft + PaddingLeft(this);
        iMaxX = iLeft + GetResolvedWidth() - PaddingRight(this);
        iMinY = iTop - GetResolvedHeight() + PaddingBottom(this);
        iMaxY = iTop - PaddingTop(this);
    }
    Clamp(iMinX, iClipMinX, iClipMaxX);
    Clamp(iMinY, iClipMinY, iClipMaxY);
    Clamp(iMaxX, iClipMinX, iClipMaxX);
    Clamp(iMaxY, iClipMinY, iClipMaxY);
    if (m_iClipMinX != iMinX) m_bFlagVisibilityChanged = true;
    m_iClipMinX = iMinX;
    if (m_iClipMaxX != iMaxX) m_bFlagVisibilityChanged = true;
    m_iClipMaxX = iMaxX;
    if (m_iClipMinY != iMinY) m_bFlagVisibilityChanged = true;
    m_iClipMinY = iMinY;
    if (m_iClipMaxY != iMaxY) m_bFlagVisibilityChanged = true;
    m_iClipMaxY = iMaxY;
    if (GetClipMaxX(this) - GetClipMinX(this) >= GetResolvedWidth() && GetClipMaxY(this) - GetClipMinY(this) >= GetResolvedHeight()) m_bFlagClippingChanged = false;
    else m_bFlagClippingChanged = true;
}

bool Element::CheckMouseEventInElement(int iX, int iY) {   // 0x00587730
    int iMouseX = iX;
    int iMouseY = iY;
    Element* pMenu = TopLevelParent(this);
    if (PropertyTypeOf(pMenu, UI_PROPERTY_CURSOR_SCALE)) {
        float fScale = pMenu->GetProperty(UI_PROPERTY_CURSOR_SCALE, 2, 0, 0).m_fFloat;
        if (fScale >= 0.0f) {
            iMouseX = (int)(iX * fScale);
            iMouseY = (int)(iY * fScale);
        }
    }
    if (!m_bVisible) return false;
    Element* pElement = this;
    if (m_pParent->m_iContentType == UI_PROPERTY_TEXT) pElement = m_pParent;
    int iLeft = pElement->m_iAbsoluteX;
    int iTop = pElement->m_iAbsoluteY;
    if (pElement->m_bHitTestNodeBox) {
        iLeft += pElement->m_iNodeMinX;
        iTop -= pElement->m_iNodeMinY;
    }
    int iRight = iLeft + pElement->GetResolvedWidth();
    int iBottom = iTop - pElement->GetResolvedHeight();
    if (iLeft == INT_MIN || iRight == INT_MAX || iBottom == INT_MIN || iTop == INT_MAX || iLeft == iRight || iTop == iBottom) return false;
    if (iMouseX < iLeft || iMouseX > iRight || iMouseY < iBottom || iMouseY > iTop) return false;
    Element* pParent = pElement->m_pParent;
    if (!pParent) return true;
    if (iMouseX < pParent->m_iClipMinX || iMouseX > pParent->m_iClipMaxX || iMouseY < pParent->m_iClipMinY || iMouseY > pParent->m_iClipMaxY) return false;
    return true;
}
