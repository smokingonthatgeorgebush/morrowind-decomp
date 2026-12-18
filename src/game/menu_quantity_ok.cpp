// The quantity menu's OK button: moving the chosen number of items. Function
// names are working names.
#include <game/inventory_data.h>
#include <game/ui.h>

extern UI_ID g_idMenuBarter;                        // 0x007d2704
extern UI_ID g_idMenuInventory;                     // 0x007d3988
extern UI_ID g_idMenuQuantity;                      // 0x007d5280
extern UI_ID g_idMenuQuantity_brick;                // 0x007d52b4
extern UI_ID g_idMenuQuantity_iamount;              // 0x007d52ec
extern UI_ID g_idMenuQuantity_object;               // 0x007d5318

void UI_SelectInventoryTile(InventoryTile* pTile, int iCount, Element* pElement);   // 0x005cbae0
void UI_MoveBarterTile(InventoryTile* pTile, int iCount, Element* pElement);        // 0x005a4310: working name
void UI_MoveContentsTile(InventoryTile* pTile, int iCount, Element* pElement, int iUnknown);   // 0x005b4d70: working name
bool __cdecl MenuInventory_OnUpdate(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005cadd0
bool __cdecl UI_BarterOnUpdateOffer(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005a4180: working name
bool __cdecl UI_BarterOnUpdate(Element* pElement, int iA, int iB, int iC, Element* pSource);        // 0x005a3e80: working name
bool __cdecl UI_InventoryOnUpdateDrag(Element* pElement, int iA, int iB, int iC, Element* pSource); // 0x005cb530: working name

bool __cdecl UI_QuantityMenuOk() {   // 0x006037c0
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    PropertyKey kAmount = *(PropertyKey*)&g_idMenuQuantity_iamount;
    int iCount = pMenu->GetProperty(kAmount, 1, 0, 0).m_iInteger;
    PropertyKey kObject = *(PropertyKey*)&g_idMenuQuantity_object;
    InventoryTile* pTile = (InventoryTile*)pMenu->GetProperty(kObject, 8, 0, 0).m_pPointer;
    if (pTile) {
        PropertyKey kBrick = *(PropertyKey*)&g_idMenuQuantity_brick;
        Element* pBrick = (Element*)pMenu->GetProperty(kBrick, 8, 0, 0).m_pPointer;
        if (pTile->m_iTileType == 2) {
            UI_SelectInventoryTile(pTile, iCount, pBrick);
            MenuInventory_OnUpdate(UI_FindMenu(g_idMenuInventory), 0xFFFF8044, 0, 0, 0);
            if (UI_FindMenu(g_idMenuBarter)) UI_BarterOnUpdateOffer(pMenu, 0, 0, 0, pMenu);
        } else if (pTile->m_iTileType == 4) {
            UI_MoveContentsTile(pTile, iCount, pBrick, 0);
        } else {
            UI_MoveBarterTile(pTile, iCount, pBrick);
            UI_BarterOnUpdate(UI_FindMenu(g_idMenuBarter), 0xFFFF8044, 0, 0, 0);
            UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
        }
        pMenu = UI_FindMenu(g_idMenuQuantity);
        if (pMenu) delete pMenu;
    }
    return true;
}
