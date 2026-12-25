// Inventory-select menu confirmed: stores the chosen item/count, calls the callback kept in
// the menu's func property, then closes the menu.
#include <game/ui.h>

extern UI_ID g_idMenuInventorySelect;           // 0x007d3c14
extern UI_ID g_idMenuInventorySelect_object;    // 0x007d3b7a
extern UI_ID g_idMenuInventorySelect_extra;     // 0x007d3c48
extern UI_ID g_idMenuInventorySelect_count;     // 0x007d3bce
extern UI_ID g_idMenuInventorySelect_container; // 0x007d3c32
extern UI_ID g_idMenuInventorySelect_container_object;   // 0x007d3c3c
extern UI_ID g_idMenuInventorySelect_func;      // 0x007d3c68

typedef void (*InventorySelectFunc)(Element* pMenu, int iEvent, int iA, int iB, Element* pSource);

bool UI_InventorySelectDone(int iA, int iB, int iC, int iD, int iConfirm) {
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu && iConfirm) {
        { PropertyValue kEvent; kEvent.m_iInteger = (short)0x80B4;
          pMenu->SetProperty(g_idMenuInventorySelect_object, kEvent, 0x10); }
        { PropertyValue kEvent; kEvent.m_iInteger = (short)0x80B4;
          pMenu->SetProperty(g_idMenuInventorySelect_extra, kEvent, 0x10); }
        { PropertyValue kZero; kZero.m_iInteger = 0;
          pMenu->SetProperty(g_idMenuInventorySelect_count, kZero, 1); }
        { PropertyValue kEvent; kEvent.m_iInteger = (short)0x80B4;
          pMenu->SetProperty(g_idMenuInventorySelect_container, kEvent, 0x10); }
        { PropertyValue kEvent; kEvent.m_iInteger = (short)0x80B4;
          pMenu->SetProperty(g_idMenuInventorySelect_container_object, kEvent, 0x10); }
        InventorySelectFunc pFunc = (InventorySelectFunc)pMenu->GetProperty((unsigned short)g_idMenuInventorySelect_func, 0x20, 0, 0).m_pPointer;
        if (pFunc) pFunc(pMenu, UI_PROPERTY_NULL, 0, 0, pMenu);
        delete pMenu;
    }
    return true;
}
