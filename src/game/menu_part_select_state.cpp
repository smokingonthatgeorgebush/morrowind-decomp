// Three handlers that set the part-select state property of an element and
// optionally forward a click to it.
#include <game/ui.h>

extern UI_ID g_idPartTextSelect_state;          // 0x007d8382

void UpdateTextSelectColorForState(Element* pElement, Property eProperty, int iA, int iB, Element* pSource);

void UI_SetPartSelectState1(Element* pElement, bool bForward) {
    PropertyValue kValue;
    kValue.m_iInteger = 1;
    pElement->SetProperty(g_idPartTextSelect_state, kValue, 1);
    if (bForward) UpdateTextSelectColorForState(pElement, (Property)0xFFFF8032, 0, 0, pElement);
}

void UI_SetPartSelectState2(Element* pElement, bool bForward) {
    PropertyValue kValue;
    kValue.m_iInteger = 2;
    pElement->SetProperty(g_idPartTextSelect_state, kValue, 1);
    if (bForward) UpdateTextSelectColorForState(pElement, (Property)0xFFFF8032, 0, 0, pElement);
}

void UI_SetPartSelectState4(Element* pElement, bool bForward) {
    PropertyValue kValue;
    kValue.m_iInteger = 4;
    pElement->SetProperty(g_idPartTextSelect_state, kValue, 1);
    if (bForward) UpdateTextSelectColorForState(pElement, (Property)0xFFFF8032, 0, 0, pElement);
}
