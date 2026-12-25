// Opens the spellmaking menu.
#include <game/ui.h>
#include <game/world_controller.h>

void UI_BuildSpellmakingMenu(Element* pMenu);      // 0x00620b30
void LoadMenuPosition(Element* pMenu, int iArg);    // 0x005972c0
void UI_IsConsoleEvent();                            // 0x0058f790: event handler
void UI_SpellmakingReflow();                            // 0x00621520: event handler
bool UI_FocusSpellmakingName();   // 0x00623310

void UI_OpenSpellmakingMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuSpellmaking);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuSpellmaking);
        UI_BuildSpellmakingMenu(pMenu);
        pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)&UI_IsConsoleEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_UPDATE, (int)&UI_SpellmakingReflow, 0x20);
        pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)&UI_FocusSpellmakingName, 0x20);
    }
    LoadMenuPosition(pMenu, 0);
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
