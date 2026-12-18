// Applies the menu alpha setting to an element tree: elements flagged 0x80BD in property
// 0xFFFF8051 take the current menu alpha and refresh their scene node.
#include <game/ui.h>
#include <game/world_controller.h>

static inline void CopyFloat(float& fTo, float fFrom) { fTo = fFrom; }

void UI_ApplyMenuAlpha(Element* pElement) {
    if (pElement) {
        if ((unsigned short)pElement->GetProperty((Property)0xFFFF8051, 0x10, 0, 0).m_iInteger == 0x80BD) {
            CopyFloat(pElement->m_fAlpha, g_pWorldController->m_fMenuAlpha);
            pElement->m_bFlagColourChanged = true;
            pElement->UpdateSceneColour();
            pElement->UpdateSceneNodeIfShown(true);
        }
        Element** pp = pElement->m_vChildren.begin();
        Element** ppEnd = pElement->m_vChildren.end();
        for (; pp != ppEnd; ++pp) UI_ApplyMenuAlpha(*pp);
    }
}
