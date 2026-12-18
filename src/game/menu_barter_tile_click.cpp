// Clicking an item on the barter menu. Function names are working names.
#include <game/inventory_data.h>
#include <game/object.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBarter;                        // 0x007d2704
extern UI_ID g_idMenuBarter_Container;              // 0x007d2822
extern UI_ID g_idMenuBarter_Thing;                  // 0x007d284c

void UI_MoveBarterTile(InventoryTile* pTile, int iCount, Element* pElement);        // 0x005a4310: working name
bool __cdecl UI_InventoryOnUpdateDrag(Element* pElement, int iA, int iB, int iC, Element* pSource); // 0x005cb530: working name
Element* __cdecl UI_FindHelpLayerElement(int iID);  // 0x00595a10: working name
void __cdecl UI_ShowNotice(const char* pcText, int iA, int iB);   // 0x005f90c0: working name
void __cdecl UI_ShowCountMenu(const char* pcName, float fCount, InventoryTile* pTile, Element* pElement,
                              int iA, int iB);      // 0x00603170: working name
void __cdecl UI_DropDraggedTile(int iA, int iB);    // 0x005a4820: working name

// The input state read for the shift and control keys. Working names.
struct UI_KeyState {
    char m_acHeader[0x9C];
    unsigned int m_uiModifiers;                     // +0x9C
};

// NOT MATCHING YET (0x005a4180): the original keeps the menu in ebx and the tile's element
// in edi, ours swaps them; container value locals, declaration order, early returns and
// count locals did not change it.
bool __cdecl UI_BarterClickTile(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource) {   // 0x005a4180
    if (pSource) {
        Element* pMenu = UI_FindMenu(g_idMenuBarter);
        if (pMenu) {
            if (!UI_FindHelpLayerElement(0xFFFF8106)) {
                PropertyKey kThing = *(PropertyKey*)&g_idMenuBarter_Thing;
                InventoryTile* pTile = (InventoryTile*)pSource->GetProperty(kThing, 8, 0, 0).m_pPointer;
                if (pTile) {
                    Element* pTileElement = pTile->m_pElement;
                    PropertyKey kContainer;
                    kContainer.m_id = g_idMenuBarter_Container;
                    int iContainer = pMenu->GetProperty(kContainer, 8, 0, 0).m_iInteger;
                    pTileElement->SetProperty((Property)(unsigned short)g_idMenuBarter_Container, iContainer, 8);
                    if (pTile->m_bIsBoundItem) {
                        UI_ShowNotice((const char*)g_pWorldController->GetGameSettingValue(0x274), 0, 1);
                    } else {
                        unsigned int uiKeys =
                            ((UI_KeyState*)g_pWorldController->m_pMenuController->m_pMenuInputController)->m_uiModifiers;
                        if (uiKeys & 4) {
                            UI_MoveBarterTile(pTile, pTile->m_iCount, pTileElement);
                            UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
                            return true;
                        }
                        if (pTile->m_iCount != 1 && !(uiKeys & 2)) {
                            UI_ShowCountMenu(pTile->m_pItem->GetName(), (float)pTile->m_iCount, pTile, pTileElement, 1, 0);
                            return true;
                        }
                        UI_MoveBarterTile(pTile, 1, pTileElement);
                        UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
                    }
                }
            } else {
                UI_DropDraggedTile(1, 0);
            }
        }
    }
    return true;
}
