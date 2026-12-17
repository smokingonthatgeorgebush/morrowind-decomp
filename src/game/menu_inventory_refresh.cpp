// Inventory menu update: refreshes it if it is closed, otherwise re-lays it out.
#include <game/ui.h>

extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern bool g_bUnknown7D3B6C;                   // 0x007d3b6c

void UpdateInventoryCharacterImage(int iArg);                    // 0x005cd2a0

void UI_UpdateInventoryMenu(int iA, UI_ID idEvent, int iB, int iC, int iD) {
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (!pMenu) {
        UI_RefreshInventoryMenu();
        return;
    }
    bool bPending = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    pMenu->ShowWithEvent(false);
    if (g_bUnknown7D3B6C) UpdateInventoryCharacterImage(0);
    if (!bPending) pMenu->PerformLayout(1);
    UI_SaveMenuPosition(pMenu, 0);
}
