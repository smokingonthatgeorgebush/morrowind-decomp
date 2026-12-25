// Reads the UI_PROPERTY_ALIGN_Y (flow UI_PROPERTY_TOP_TO_BOTTOM) or UI_PROPERTY_ALIGN_X float of a scroll bar's back part.
#include <game/ui.h>

extern UI_ID g_idPartScrollBar_bar_back;                 // 0x007d8062
extern UI_ID g_idPartScrollBar_flow;                 // 0x007d7ff0

float UI_ScrollBarGetFlowValue(Element* pElement) {
    Element* pBar = pElement->FindChild(g_idPartScrollBar_bar_back);
    PropertyKey kKey = *(PropertyKey*)&g_idPartScrollBar_flow;
    if ((unsigned short)pElement->GetProperty(kKey, 0x10, 0, 0).m_iInteger == 0x80CC) {
        return pBar->GetProperty(UI_PROPERTY_ALIGN_Y, 2, 0, 0).m_fFloat;
    }
    return pBar->GetProperty(UI_PROPERTY_ALIGN_X, 2, 0, 0).m_fFloat;
}
