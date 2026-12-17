// Click handlers that open the attributes menu with a value, and the barter
// menu's press handlers.
#include <game/ui.h>

extern UI_ID g_idMenuBarter;                    // 0x007d2704
extern UI_ID g_idMenuBarter_pressed;            // 0x007d26aa
extern int g_dwUnknown7D2874;                   // 0x007d2874
extern char g_szOne[];                          // 0x007b6114
extern char g_szTwo[];                          // 0x007b6118

void UpdateTextSelectColorForState(Element* pElement, Property eProperty, int iA, int iB, Element* pSource);
bool UI_BarterPriceDown(int iA, int iB, int iC, int iD, int iE);
bool UI_BarterPriceUp(int iA, int iB, int iC, int iD, int iE);

bool UI_AttributeOneClick(Element* pElement, int iB, int iC, int iD, int iE) {
    if (pElement) {
        UI_OpenAttributesMenu();
        UI_SetAttributesMenuValues(iE, (int)g_szOne);
        UpdateTextSelectColorForState(pElement, (Property)0xFFFF8032, 0, 0, pElement);
    }
    return true;
}

bool UI_AttributeTwoClick(Element* pElement, int iB, int iC, int iD, int iE) {
    if (pElement) {
        UI_OpenAttributesMenu();
        UI_SetAttributesMenuValues(iE, (int)g_szTwo);
        UpdateTextSelectColorForState(pElement, (Property)0xFFFF8032, 0, 0, pElement);
    }
    return true;
}

bool UI_BarterPressedA(int iA, int iB, int iC, int iD, int iE) {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyValue kOne;
        kOne.m_iInteger = 1;
        pMenu->SetProperty(g_idMenuBarter_pressed, kOne, 1);
        g_dwUnknown7D2874 = 0;
        UI_BarterPriceDown(iA, iB, iC, iD, iE);
    }
    return true;
}

bool UI_BarterPressedB(int iA, int iB, int iC, int iD, int iE) {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyValue kOne;
        kOne.m_iInteger = 1;
        pMenu->SetProperty(g_idMenuBarter_pressed, kOne, 1);
        g_dwUnknown7D2874 = 0;
        UI_BarterPriceUp(iA, iB, iC, iD, iE);
    }
    return true;
}
