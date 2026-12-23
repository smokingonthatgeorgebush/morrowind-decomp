// Whether the inventory menu's filter buttons let an item's tile show.
// MWSE name.
#include <game/inventory_data.h>
#include <game/object.h>
#include <game/ui.h>

extern UI_ID g_idMenuInventory;                     // 0x007d3988
extern UI_ID g_idMenuInventory_worn_filter;         // 0x007d3a9e
extern UI_ID g_idMenuInventory_FilterOnOff;         // 0x007d3a58
extern UI_ID g_idMenuInventory_magic_filter;        // 0x007d3978
extern UI_ID g_idMenuInventory_weapon_filter;       // 0x007d394c
extern UI_ID g_idMenuInventory_apparel_filter;      // 0x007d3a18
extern UI_ID g_idMenuInventory_misc_filter;         // 0x007d3914

// The key is the last argument so that it is read before the button is
// looked up, as in the original.
static inline int IsOn(Element* pButton, PropertyKey kKey) {
    return pButton->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

// With the worn filter on everything shows. Otherwise the item's category
// button must be on; an enchanted item also shows under the magic button.
// The menu is used before it is tested (as in the original).
bool TES3_FilterInventoryTile(InventoryTile* pTile, BaseObject* pItem) {   // 0x005cc720
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    bool bShow = true;
    Element* pWorn = pMenu->Get58(g_idMenuInventory_worn_filter);
    if (pWorn && IsOn(pWorn, *(PropertyKey*)&g_idMenuInventory_FilterOnOff)) return bShow;
    if (pMenu) {
        switch (pItem->m_kObjectType.Get()) {
        case 'HCLA':
        case 'HCNE':
            if (!IsOn(pMenu->Get58(g_idMenuInventory_magic_filter), *(PropertyKey*)&g_idMenuInventory_FilterOnOff))
                bShow = false;
            break;
        case 'PAEW':
        case 'OMMA':
            if (!IsOn(pMenu->Get58(g_idMenuInventory_weapon_filter), *(PropertyKey*)&g_idMenuInventory_FilterOnOff))
                bShow = false;
            break;
        case 'OMRA':
        case 'TOLC':
            if (!IsOn(pMenu->Get58(g_idMenuInventory_apparel_filter), *(PropertyKey*)&g_idMenuInventory_FilterOnOff))
                bShow = false;
            break;
        case 'KCOL':
        case 'CSIM':
        case 'APER':
        case 'APPA':
        case 'BORP':
        case 'HGIL':
        case 'KOOB':
        case 'RGNI':
            if (!IsOn(pMenu->Get58(g_idMenuInventory_misc_filter), *(PropertyKey*)&g_idMenuInventory_FilterOnOff))
                bShow = false;
            break;
        }
        if (pItem->GetEnchantment()
            && IsOn(pMenu->Get58(g_idMenuInventory_magic_filter), *(PropertyKey*)&g_idMenuInventory_FilterOnOff))
            bShow = true;
    }
    return bShow;
}
