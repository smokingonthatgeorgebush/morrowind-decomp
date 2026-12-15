// The inventory select menu (MenuInventorySelect): getters for the properties
// the menu keeps (the chosen object and extra data, the count and the filters).
#include <game/ui.h>

extern UI_ID g_idMenuInventorySelect;                // 0x007d3c14
extern UI_ID g_idMenuInventorySelect_object;         // 0x007d3b7a
extern UI_ID g_idMenuInventorySelect_count;          // 0x007d3bce
extern UI_ID g_idMenuInventorySelect_filter_extra;   // 0x007d3c16
extern UI_ID g_idMenuInventorySelect_extra;          // 0x007d3c48
extern UI_ID g_idMenuInventorySelect_filter_object;  // 0x007d3c88

void* UI_GetInventorySelectObject() {
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuInventorySelect_object;
        return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    }
    return 0;
}

void* UI_GetInventorySelectExtra() {
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuInventorySelect_extra;
        return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    }
    return 0;
}

int UI_GetInventorySelectCount() {
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuInventorySelect_count;
        return pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
    }
    return 0;
}

void* UI_GetInventorySelectFilterObject() {
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuInventorySelect_filter_object;
        return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    }
    return 0;
}

void* UI_GetInventorySelectFilterExtra() {
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuInventorySelect_filter_extra;
        return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    }
    return 0;
}
