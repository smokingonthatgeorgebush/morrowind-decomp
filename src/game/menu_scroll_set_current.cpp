// A scroll part: reset the bar, then set its position to the requested value.
#include <game/ui.h>

extern UI_ID g_idUnknown7D8134;                 // 0x007d8134
extern UI_ID g_idUnknown7D8214;                 // 0x007d8214
extern UI_ID g_idUnknown7D8228;                 // 0x007d8228
extern UI_ID g_idUnknown7D81CC;                 // 0x007d81cc
extern UI_ID g_idPartScrollBar_current;         // 0x007d8078

void UpdateStatsScrollPane(Element* pElement, int iEvent, int iA, int iB, Element* pBar);   // 0x00649870

void UI_ScrollSetCurrent(Element* pElement, int iValue) {
    Element* pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8134);
    if (!pPart) pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8214);
    if (!pPart) pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8228);
    Element* pBar = pPart->FindChild(g_idUnknown7D81CC);
    PropertyValue kNone;
    kNone.m_iInteger = -1;
    pBar->SetProperty(g_idPartScrollBar_current, kNone, 1);
    pBar->SetProperty(g_idPartScrollBar_current, iValue, 1);
    UpdateStatsScrollPane(pElement, UI_PROPERTY_NULL, 0, 0, pBar);
}
