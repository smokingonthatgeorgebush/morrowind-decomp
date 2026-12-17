// Sets the multiplayer-style fill bar of the Multi menu: the bar's maximum and current
// values, then the colour channels of the 0xFFFF80FD/0xFFFF80FE colours.
#include <game/ui.h>

extern UI_ID g_idMenuMulti;                     // 0x007d4ab0
extern UI_ID g_idMenuMulti_weapon_fill;         // 0x007d4a36
extern UI_ID g_idPartFillbar_max;               // 0x007d7ad6
extern UI_ID g_idPartFillbar_current;           // 0x007d7ad8
extern UI_ID g_idPartFillbar_red;               // 0x007d7b44
extern UI_ID g_idPartFillbar_green;             // 0x007d7ad4
extern UI_ID g_idPartFillbar_blue;              // 0x007d7a6c

static inline void SetFloatProperty(Element* pElement, const UI_ID& idProperty, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    pElement->SetProperty((Property)idProperty, kValue, 2);
}

void UI_SetMultiFillBar(int iCurrent, int iMax, float fA, float fB, float fC) {
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pBar = pMenu->FindChild(g_idMenuMulti_weapon_fill);
        if (iMax > 0) pBar->SetProperty(g_idPartFillbar_max, iMax, 1);
        pBar->SetProperty(g_idPartFillbar_current, iCurrent, 1);
        PropertyValue kRed;
        kRed.m_fFloat = UI_GetColorRed(0xFFFF80FD);
        pBar->SetProperty(g_idPartFillbar_red, kRed, 2);
        SetFloatProperty(pBar, g_idPartFillbar_green, UI_GetColorGreen(0xFFFF80FE));
        SetFloatProperty(pBar, g_idPartFillbar_blue, UI_GetColorBlue(0xFFFF80FD));
    }
}
