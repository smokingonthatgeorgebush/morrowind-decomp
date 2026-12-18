// Clicking one of the item filters in the inventory or barter menu: that filter
// goes on and the others off. Function names are working names.
#include <game/ui.h>

extern UI_ID g_idMenuBarter;                        // 0x007d2704
extern UI_ID g_idMenuBarter_MagicFilter;            // 0x007d26ac
extern UI_ID g_idMenuBarter_WeaponFilter;           // 0x007d26c0
extern UI_ID g_idMenuBarter_FilterOnOff;            // 0x007d274c
extern UI_ID g_idMenuBarter_Wornfilter;             // 0x007d2780
extern UI_ID g_idMenuBarter_MiscFilter;             // 0x007d2850
extern UI_ID g_idMenuBarter_ApparelFilter;          // 0x007d2852
extern bool g_bUnknown7D2898;                       // 0x007d2898
extern UI_ID g_idMenuInventory;                     // 0x007d3988
extern UI_ID g_idMenuInventory_worn_filter;         // 0x007d3a9e
extern UI_ID g_idMenuInventory_FilterOnOff;         // 0x007d3a58
extern UI_ID g_idMenuInventory_weapon_filter;       // 0x007d394c
extern UI_ID g_idMenuInventory_apparel_filter;      // 0x007d3a18
extern UI_ID g_idMenuInventory_magic_filter;        // 0x007d3978
extern UI_ID g_idMenuInventory_misc_filter;         // 0x007d3914
extern bool g_bUnknown7D3B64;                       // 0x007d3b64

void __cdecl UI_SetButtonState4(Element* pElement);        // 0x00639e40
void __cdecl UI_SetButtonState1(Element* pElement);        // 0x00639e20: working name
bool __cdecl UI_WidgetButton_UpdateStateColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x00639e60
bool __cdecl UI_WidgetButton_UpdateOverColor(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x0063a140
void UI_UpdateBarterTotals();                       // 0x005a5620: working name

static inline PropertyValue UI_NullValue() {
    PropertyValue kValue;
    kValue.m_pPointer = 0;
    return kValue;
}

#define FILTER_OFF(button, onoff) \
    if (button && button != pElement) { \
        button->SetProperty((Property)(unsigned short)onoff, UI_NullValue(), 1); \
        UI_SetButtonState1(button); \
        UI_WidgetButton_UpdateStateColor(button, 0xFFFF8032, 0, 0, button); \
    }

#define FILTER_CLICK(Name, menu, onoff, flag, weapon, apparel, magic, misc, worn, Refresh) \
bool __cdecl Name(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource) { \
    Element* pMenu = UI_FindMenu(menu); \
    PropertyKey kOn = *(PropertyKey*)&onoff; \
    if (pElement->GetProperty(kOn, 1, 0, 0).m_iInteger == 0) { \
        bool bPending = pMenu->m_iUpdateReqTimestamp != 0; \
        pMenu->TimingUpdate(); \
        PropertyKey kAgain = *(PropertyKey*)&onoff; \
        if (pElement->GetProperty(kAgain, 1, 0, 0).m_iInteger == 0) { \
            PropertyValue kValue; \
            kValue.m_iInteger = 1; \
            pElement->SetProperty((Property)(unsigned short)onoff, kValue, 1); \
            UI_SetButtonState4(pElement); \
            flag = true; \
            Element* pWeapon = pMenu->FindChild(weapon); \
            Element* pApparel = pMenu->FindChild(apparel); \
            Element* pMagic = pMenu->FindChild(magic); \
            Element* pMisc = pMenu->FindChild(misc); \
            Element* pWorn = pMenu->FindChild(worn); \
            FILTER_OFF(pWeapon, onoff) \
            FILTER_OFF(pApparel, onoff) \
            FILTER_OFF(pMagic, onoff) \
            FILTER_OFF(pMisc, onoff) \
            FILTER_OFF(pWorn, onoff) \
            Refresh(); \
            if (!bPending) pMenu->PerformLayout(1); \
            UI_ScrollPane_UpdateScrollBars(pMenu); \
            UI_WidgetButton_UpdateOverColor(pElement, iEvent, iData0, iData1, pElement); \
        } \
    } \
    return true; \
}

FILTER_CLICK(UI_BarterFilterClick, g_idMenuBarter, g_idMenuBarter_FilterOnOff, g_bUnknown7D2898,
             g_idMenuBarter_WeaponFilter, g_idMenuBarter_ApparelFilter, g_idMenuBarter_MagicFilter,
             g_idMenuBarter_MiscFilter, g_idMenuBarter_Wornfilter, UI_UpdateBarterTotals)   // 0x005a51d0
FILTER_CLICK(UI_InventoryFilterClick, g_idMenuInventory, g_idMenuInventory_FilterOnOff, g_bUnknown7D3B64,
             g_idMenuInventory_weapon_filter, g_idMenuInventory_apparel_filter, g_idMenuInventory_magic_filter,
             g_idMenuInventory_misc_filter, g_idMenuInventory_worn_filter, UI_UpdateInventoryTiles)   // 0x005cc4c0
