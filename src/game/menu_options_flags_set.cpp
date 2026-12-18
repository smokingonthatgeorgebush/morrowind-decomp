// Marks three elements (found by id) with the same property value.
#include <game/ui.h>

extern UI_ID g_idUnknown7D4D2C;                 // 0x007d4d2c
extern UI_ID g_idUnknown7D4CC8;                 // 0x007d4cc8
extern UI_ID g_idUnknown7D4D10;                 // 0x007d4d10
extern UI_ID g_idUnknown7D4CA4;                 // 0x007d4ca4

void __cdecl UI_StackNotifications();   // 0x005f97d0

void UI_MarkThreeElements() {
    Element* pA = UI_FindHelpLayerMenu(g_idUnknown7D4D2C);
    Element* pB = UI_FindHelpLayerMenu(g_idUnknown7D4CC8);
    Element* pC = UI_FindHelpLayerMenu(g_idUnknown7D4D10);
    if (pC) {
        PropertyValue kValue;
        kValue.m_iInteger = (short)0x80BE;
        pC->SetProperty(g_idUnknown7D4CA4, kValue, 0x10);
    }
    if (pB) {
        PropertyValue kValue;
        kValue.m_iInteger = (short)0x80BE;
        pB->SetProperty(g_idUnknown7D4CA4, kValue, 0x10);
    }
    if (pA) {
        PropertyValue kValue;
        kValue.m_iInteger = (short)0x80BE;
        pA->SetProperty(g_idUnknown7D4CA4, kValue, 0x10);
    }
    UI_StackNotifications();
}
