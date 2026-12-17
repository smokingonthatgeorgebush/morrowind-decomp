// Opens the spellmaking menu.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSpellmaking;                    // 0x007d698c

void UI_BuildSpellmakingMenu(Element* pMenu);      // 0x00620b30
void LoadMenuPosition(Element* pMenu, int iArg);    // 0x005972c0
void FUN_0058f790();                            // 0x0058f790: event handler
void FUN_00621520();                            // 0x00621520: event handler
void FUN_00623310();                            // 0x00623310: event handler

void UI_OpenSpellmakingMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuSpellmaking);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuSpellmaking);
        UI_BuildSpellmakingMenu(pMenu);
        pMenu->SetProperty((Property)0xFFFF8043, (int)&FUN_0058f790, 0x20);
        pMenu->SetProperty((Property)0xFFFF8036, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8037, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8044, (int)&FUN_00621520, 0x20);
        pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00623310, 0x20);
    }
    LoadMenuPosition(pMenu, 0);
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
