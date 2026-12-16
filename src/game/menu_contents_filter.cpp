// Event filter for the contents menu: events pass unless they come from outside the
// inventory menu.
#include <game/ui.h>

extern UI_ID g_idMenuContents;                  // 0x007d3098
extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern float g_fUnknown7D3184;                  // 0x007d3184

bool UI_ContentsEventFilter(Element* pElement, int iEvent, int iA, int iB, Element* pSource) {
    if (!pElement) return false;
    if (pElement->m_id != g_idMenuContents) return true;
    if (pSource == UI_FindMenu(g_idMenuInventory)) return true;
    if (pSource) return false;
    if (g_fUnknown7D3184 == 0.0f) return true;
    return false;
}
