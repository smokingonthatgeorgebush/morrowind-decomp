// Clicking a tile in the contents (container) menu. Working names.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuContents;                      // 0x007d3098
extern UI_ID g_idMenuContents_Container;            // 0x007d3072
extern UI_ID g_idMenuContents_Thing;                // 0x007d308c
extern float g_fUnknown7D3184;                      // 0x007d3184
extern bool g_bUnknown7D3178;                       // 0x007d3178

// The callers test only al. (MenuController::IsInventoryMenuUsable, as the
// definition in menu_usable_checks.cpp declares it, returns an int.)
class UI_MenuState {
public:
    bool IsInventoryMenuUsable();                   // 0x00596810
};

Element* FUN_00595a10(UI_ID id);                    // 0x00595a10
void UI_MoveContentsTile(InventoryTile* pTile, int iCount, Element* pElement, int iUnknown);   // 0x005b4d70
void FUN_005b5d00(int iA, int iB);                  // 0x005b5d00
void UI_UpdateContentsEncumbrance();                // 0x005b7830

// Moves the clicked tile's item (all of it with the modifier for a stack,
// one with the other) unless a tile is already being dragged; a bound item
// cannot be moved. The menu's layout is redone even when the menu is gone,
// as in the original.
bool __cdecl UI_ContentsTileClicked(Element* pElement, int iA, int iB, int iC, Element* pSource) {   // 0x005b4bd0
    if (!pSource || !((UI_MenuState*)g_pWorldController->m_pMenuController)->IsInventoryMenuUsable()) return true;
    Element* pMenu = UI_FindMenu(g_idMenuContents);
    if (pMenu) {
        if (!FUN_00595a10(0xFFFF8106)) {
            PropertyKey kContainer;
            kContainer.m_id = g_idMenuContents_Container;
            void* pContainer = pMenu->GetProperty(kContainer, 8, 0, 0).m_pPointer;
            pSource->SetProperty((Property)(unsigned short)g_idMenuContents_Container, (int)pContainer, 8);
            pSource->GetProperty((Property)(unsigned short)g_idMenuContents_Thing, 8, 0, 0);
            PropertyKey kThing = *(PropertyKey*)&g_idMenuContents_Thing;
            InventoryTile* pTile = (InventoryTile*)pSource->GetProperty(kThing, 8, 0, 0).m_pPointer;
            if (!pTile) return true;
            Element* pTileElement = pTile->m_pElement;
            if (pTile->m_bIsBoundItem) {
                UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x27C), 0, true);
                return true;
            }
            int iModifiers = g_pWorldController->m_pMenuController->m_pMenuInputController->m_iUnknown9C;
            if (iModifiers & 4) UI_MoveContentsTile(pTile, pTile->m_iCount, pTileElement, 0);
            else if (iModifiers & 2) UI_MoveContentsTile(pTile, 1, pTileElement, 0);
            else UI_MoveContentsTile(pTile, 0, pTileElement, 0);
            UI_UpdateEncumbrance();
            if (g_fUnknown7D3184 != 0.0f) UI_UpdateContentsEncumbrance();
        } else {
            FUN_00595a10(0xFFFF8106);
            FUN_005b5d00(1, 0);
            UI_UpdateEncumbrance();
            if (g_fUnknown7D3184 != 0.0f) UI_UpdateContentsEncumbrance();
        }
    }
    g_bUnknown7D3178 = true;
    pMenu->PerformLayout(1);
    return true;
}
