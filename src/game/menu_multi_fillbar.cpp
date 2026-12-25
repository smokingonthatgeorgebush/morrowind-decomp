// Sets the multiplayer-style fill bar of the Multi menu: the bar's maximum and current
// values, then the colour channels of the UI_PROPERTY_WEAPON_FILL_COLOR/UI_PROPERTY_MAGIC_FILL_COLOR colours.
#include <game/ui.h>

extern UI_ID g_idMenuMulti_weapon_fill;         // 0x007d4a36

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
        kRed.m_fFloat = UI_GetColorRed(UI_PROPERTY_WEAPON_FILL_COLOR);
        pBar->SetProperty(g_idPartFillbar_red, kRed, 2);
        SetFloatProperty(pBar, g_idPartFillbar_green, UI_GetColorGreen(UI_PROPERTY_MAGIC_FILL_COLOR));
        SetFloatProperty(pBar, g_idPartFillbar_blue, UI_GetColorBlue(UI_PROPERTY_WEAPON_FILL_COLOR));
    }
}
