// Opens the load menu.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuLoad;                      // 0x007d4080
extern UI_ID g_idMenuLoad_Loadbutton;           // 0x007d40ca
extern UI_ID g_idMenuLoad_mode;                 // 0x007d4154

void UI_BuildLoadMenu(Element* pMenu);          // 0x005dce20
void FUN_005dd7a0();                            // 0x005dd7a0
void UI_ScrollPane_UpdateScrollBars(Element* pElement);   // 0x00649e40

void UI_OpenLoadMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuLoad);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuLoad);
        UI_BuildLoadMenu(pMenu);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
        pMenu->SetProperty((Property)0xFFFF80AE, (int)&ReturnTrueHandler, 0x20);
        pMenu->SetProperty((Property)0xFFFF8036, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8037, (int)&UI_ScrollStepEvent, 0x20);
        PropertyValue kOne;
        kOne.m_fFloat = 1.0f;
        pMenu->SetProperty((Property)0xFFFF8050, kOne, 2);
    }
    pMenu->TimingUpdate();
    FUN_005dd7a0();
    Element* pButton = pMenu->FindChild(g_idMenuLoad_Loadbutton);
    pMenu->SetProperty(g_idMenuLoad_mode, (int)pButton, 8);
    pMenu->PerformLayout(1);
    UI_ScrollPane_UpdateScrollBars(pMenu);
}
