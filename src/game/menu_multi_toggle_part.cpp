// Showing or hiding a part of the HUD (the multi menu). The name is a working
// name from the function's own error message.
#include <game/debug.h>
#include <game/ui.h>

extern UI_ID g_idMenuMulti;                         // 0x007d4ab0
extern UI_ID g_idMenuMulti_fillbars_layout;         // 0x007d4b3e
extern UI_ID g_idMenuMulti_weapon_layout;           // 0x007d49fc
extern UI_ID g_idMenuMulti_magic_icons_box;         // 0x007d4a34
extern UI_ID g_idMenuMulti_magic_layout;            // 0x007d4a74
extern UI_ID g_idMenuMap_panel;                     // 0x007d45ae

void UI_LayoutMultiMenu(int iUnknown);                    // 0x005f43a0

// The multi menu, created first if it does not exist yet.
static inline Element* GetMultiMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (!pMenu) {
        UI_LayoutMultiMenu(1);
        pMenu = UI_FindMenu(g_idMenuMulti);
    }
    pMenu->TimingUpdate();
    return pMenu;
}

// The id is a parameter, so it is read before the menu is looked up.
static inline void SetPartVisible(UI_ID id, int iVisible) {
    GetMultiMenu()->Get58(id)->SetFlag57F2(iVisible);
}

// NOT MATCHING YET (0x005f65f0): 524 bytes against 468. The original keeps
// the weapon and magic ids in edi and ebx as whole dwords (the fill bar and
// map ids go through the dead iPart slot) and shares the cases' tails; ours
// spills every id to the stack and gives each case its own epilogue. Tried:
// the helper's id as UI_ID, int (sign-extends) and PropertyKey, and return in
// place of break.
// Parts: 0 the fill bars, 1 the weapon, 2 the magic icons and magic, 3 the
// map.
void __cdecl UI_ToggleMultiMenuPart(int iPart, int iVisible) {   // 0x005f65f0
    switch (iPart) {
    case 0:
        SetPartVisible(g_idMenuMulti_fillbars_layout, iVisible);
        break;
    case 1:
        SetPartVisible(g_idMenuMulti_weapon_layout, iVisible);
        break;
    case 2:
        SetPartVisible(g_idMenuMulti_magic_icons_box, iVisible);
        SetPartVisible(g_idMenuMulti_magic_layout, iVisible);
        break;
    case 3:
        SetPartVisible(g_idMenuMap_panel, iVisible);
        break;
    default:
        DebugTrace("@#$ ERROR! Bad TogglePart index number! (%i)", iPart);
        break;
    }
}
