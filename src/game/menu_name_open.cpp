// Opening the character name menu. Function names are working names.
#include <game/debug.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuName;                          // 0x007d4c64
extern UI_ID g_idMenuName_NameSpace;                // 0x007d4bd0
extern UI_ID g_idMenuName_OkNextbutton;             // 0x007d4ba8

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400
void UI_BuildNameMenu(Element* pMenu);              // 0x005f7e00
bool UI_RequestMenuModeOn(UI_ID id);                // 0x00595230
void UI_NameMenuAccept();                           // 0x005f8260: working name

void __cdecl UI_OpenNameMenu() {   // 0x005f8490
    Element* pMenu = UI_FindMenu(g_idMenuName);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuName);
        UI_BuildNameMenu(pMenu);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    Element* pName = pMenu->Get58(g_idMenuName_NameSpace);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pName;
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);

    pMenu = UI_FindMenu(g_idMenuName);
    if (pMenu) {
        if (g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[0]) {
            pMenu->TimingUpdate();
            Element* pOk = pMenu->Get58(g_idMenuName_OkNextbutton);
            pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(0x1D));
            pOk->SetProperty((Property)0xFFFF8035, (int)UI_NameMenuAccept, 0x20);
            pMenu->Get58(g_idMenuName_NameSpace);
            pMenu->SetProperty((Property)0xFFFF803F, (int)UI_NameMenuAccept, 0x20);
            pMenu->PerformLayout(1);
            pMenu->Get58(g_idMenuName_NameSpace);
        }
        PropertyKey kKey = *(PropertyKey*)&g_idMenuName_NameSpace;
        Element* pFocus = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pFocus) {
            g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pFocus;
        } else {
            DebugTrace("@#$ ERROR GETTING NAME POINTER!");
        }
        UI_RequestMenuModeOn(g_idMenuName);
    }
    pMenu->TimingUpdate();   // the original updates it even when the menu is not found
    pMenu->PerformLayout(1);
}
