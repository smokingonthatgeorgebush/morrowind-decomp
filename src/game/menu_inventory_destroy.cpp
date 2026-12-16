// Tears down the inventory menu: logs the trace, clears the selection list, removes its
// handler property and deletes it.
#include <game/ui.h>
#include <game/debug.h>
#include <game/iterated_list.h>

extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern IteratedList DAT_007d3b30;               // 0x007d3b30

void UI_DestroyInventoryMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuInventory));
        DAT_007d3b30.RemoveAll();
        pMenu->RemoveProperty((Property)0xFFFF8047);
        delete pMenu;
    }
    DAT_007d3b30.RemoveAll();
}
