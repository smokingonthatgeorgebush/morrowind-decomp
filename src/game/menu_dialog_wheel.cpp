// Sending a scroll in the dialogue menu to whichever pane the mouse is over.
// Function names are working names.
#include <stdlib.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuDialog_topics_pane;            // 0x007d3450
extern UI_ID g_idMenuDialog_scroll_pane;            // 0x007d3458

// The mouse position as far as it is read here (working names).
struct UI_MouseState {
    char m_acHeader[0x18];
    float m_fX;                                     // +0x18
    float m_fUnknown1C;
    float m_fY;                                     // +0x20
};

class UI_HitTest {
public:
    bool IsPointInside(int* piX, int* piY, int iLeft, int iRight, int iBottom, int iTop, int iUnknown);   // 0x00586ba0: working name
};

bool __cdecl UI_ScrollStepForward(Element* pElement, int iEvent, int iA, int iB, Element* pSource);   // 0x00649bb0: working name

static inline int UI_Width(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iWidth == (int)UI_PROPERTY_INHERIT) return pElement->m_pParent->GetInheritedWidth();
    return abs(pElement->m_iWidth);
}
static inline int UI_Height(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iHeight == (int)UI_PROPERTY_INHERIT) return pElement->m_pParent->GetInheritedHeight();
    return abs(pElement->m_iHeight);
}

static inline bool UI_Hit(Element* pPane, int* piX, int* piY, int iLeft, int iRight, int iBottom, int iTop) {
    return ((UI_HitTest*)pPane)->IsPointInside(piX, piY, iLeft, iRight, iBottom, iTop, 0);
}

bool __cdecl UI_DialogScroll(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource) {   // 0x005bfb10
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pTopics = pMenu->FindChild(g_idMenuDialog_topics_pane);
    Element* pScroll = pMenu->FindChild(g_idMenuDialog_scroll_pane);
    int iMouseX = (int)((UI_MouseState*)g_pWorldController->m_pMouseController)->m_fX;
    int iMouseY = (int)((UI_MouseState*)g_pWorldController->m_pMouseController)->m_fY;
    int iY = pTopics->m_iAbsoluteY;
    int iHeight = UI_Height(pTopics);
    int iX = pTopics->m_iAbsoluteX;
    int iWidth = UI_Width(pTopics);
    if (UI_Hit(pTopics, &iMouseX, &iMouseY, pTopics->m_iAbsoluteX, iX + iWidth, iY - iHeight, iY)) {
        UI_ScrollStepForward(pTopics, iEvent, iData0, iData1, pTopics);
        return true;
    }
    iY = pScroll->m_iAbsoluteY;
    iHeight = UI_Height(pScroll);
    iX = pScroll->m_iAbsoluteX;
    iWidth = UI_Width(pScroll);
    if (UI_Hit(pScroll, &iMouseX, &iMouseY, pScroll->m_iAbsoluteX, iX + iWidth, iY - iHeight, iY)) {
        UI_ScrollStepForward(pScroll, iEvent, iData0, iData1, pScroll);
        return true;
    }
    return true;
}
