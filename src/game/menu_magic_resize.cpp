// Keeping the magic menu at its width and height limits. Function names are
// working names.
#include <stdlib.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMagic;                         // 0x007d431e

struct DeferredCall {
    Element* m_pElement;
    bool (*m_pfnHandler)();
    int m_iUnused;                                  // left unset
};
struct CallSink {
    void Remove(DeferredCall kCall);                // 0x0058e7d0
};

static inline int GetWidthOf(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iWidth == 0xFFFF80CD) return pElement->m_pParent->GetInheritedWidth();
    return abs(pElement->m_iWidth);
}
static inline int GetMinWidthOf(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iUnknown0FC == 0xFFFF80CD) return pElement->m_pParent->GetUnknown0FC();
    return pElement->m_iUnknown0FC;
}
static inline int GetHeightOf(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iHeight == 0xFFFF80CD) return pElement->m_pParent->GetInheritedHeight();
    return abs(pElement->m_iHeight);
}
static inline int GetMinHeightOf(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iUnknown100 == 0xFFFF80CD) return pElement->m_pParent->GetUnknown100();
    return pElement->m_iUnknown100;
}

bool UI_MagicMenuLimitSize() {   // 0x005e2ca0
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    bool bNarrow = GetWidthOf(pMenu) == GetMinWidthOf(pMenu);
    bool bShort = GetHeightOf(pMenu) == GetMinHeightOf(pMenu);
    if (bNarrow) pMenu->SetWidth(GetMinWidthOf(pMenu));
    if (bShort) {
        pMenu->SetHeight(GetMinHeightOf(pMenu));
        pMenu->RequestRelayout();
    }
    pMenu->PerformLayout(1);
    DeferredCall kCall;
    kCall.m_pElement = pMenu;
    kCall.m_pfnHandler = UI_MagicMenuLimitSize;
    ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Remove(kCall);
    return true;
}
