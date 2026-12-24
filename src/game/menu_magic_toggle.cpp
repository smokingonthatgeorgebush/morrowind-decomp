// Toggles the magic menu: an open one is shown again at its saved position; a closed
// one is built (UI_OpenMagicMenu, inlined here by the original).
#include <game/ui.h>

extern UI_ID g_idMenuMagic;                     // 0x007d431e

void UI_BuildMagicMenu(Element* pMenu);              // 0x005dfea0
void UpdateActiveMagicEffectIcons();                            // 0x005e2480
void LoadMenuPosition(Element* pMenu, int iArg);    // 0x005972c0

void UI_ToggleMagicMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (!pMenu) {
        pMenu = UI_FindMenu(g_idMenuMagic);
        if (!pMenu) {
            pMenu = UI_CreateMenu(g_idMenuMagic);
            UI_BuildMagicMenu(pMenu);
            UpdateActiveMagicEffectIcons();
        }
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
        pMenu->TimingUpdate();
        LoadMenuPosition(pMenu, 0);
        pMenu->PerformLayout(1);
    } else {
        pMenu->TimingUpdate();
        pMenu->SetVisible(true);
        pMenu->PerformLayout(1);
        UI_SaveMenuPosition(pMenu, 0);
    }
}
