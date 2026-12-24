// Toggles the stat menu: an open one is shown again at its saved position; a closed
// one is built (UI_OpenStatMenu, inlined here by the original).
#include <game/ui.h>

extern UI_ID g_idMenuStat;                      // 0x007d6b9c

void UI_BuildStatMenu(Element* pMenu);              // 0x006241c0
void UI_LayoutStatMenu();                            // 0x00628de0
void LoadMenuPosition(Element* pMenu, int iArg);    // 0x005972c0
void UI_ScrollPane_UpdateScrollBars(Element* pElement);   // 0x00649e40

void UI_ToggleStatMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (!pMenu) {
        pMenu = UI_FindMenu(g_idMenuStat);
        if (!pMenu) {
            pMenu = UI_CreateMenu(g_idMenuStat);
            UI_BuildStatMenu(pMenu);
        }
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
        UI_LayoutStatMenu();
        LoadMenuPosition(pMenu, 0);
        UI_ScrollPane_UpdateScrollBars(pMenu);
    } else {
        pMenu->TimingUpdate();
        pMenu->SetVisible(true);
        pMenu->PerformLayout(1);
        UI_SaveMenuPosition(pMenu, 0);
    }
}
