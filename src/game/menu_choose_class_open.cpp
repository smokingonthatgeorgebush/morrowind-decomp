// Opening the class list menu. Function names are working names.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuChooseClass;                   // 0x007d2b58
extern UI_ID g_idMenuChooseClass_SelectedText;      // 0x007d2c38
extern UI_ID g_idMenuChooseClass_Okbutton;          // 0x007d2bd2
extern Element* g_pChooseClassFirstEntry;           // 0x007d2c64: working name

struct ClassGame {
    const char* GetSettingText(int iID);            // 0x0040f930
};
extern ClassGame* g_pClassGame;                     // 0x007c67dc

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400
void __cdecl UI_BuildChooseClassMenu(Element* pMenu);          // 0x005ae740
bool __cdecl UI_ChooseClassSelect(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005aef40
void __cdecl UI_SetPartSelectState4(Element*, bool);   // 0x0064cb20
void UI_ChooseClassScroll();                        // 0x00649bb0: working name
void UI_ChooseClassKey();                           // 0x00727b50: working name
void UI_ChooseClassOk();                            // 0x005aee90: working name

void UI_OpenChooseClassMenu() {   // 0x005afa00
    Element* pMenu = UI_FindMenu(g_idMenuChooseClass);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuChooseClass);
        UI_BuildChooseClassMenu(pMenu);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ChooseClassScroll, 0x20);
        pMenu->SetEventHandler(UI_PROPERTY_SCROLL_UP, UI_ChooseClassScroll);
        pMenu->SetEventHandler(UI_PROPERTY_SCROLL_DOWN, UI_ChooseClassScroll);
        pMenu->SetEventHandler(UI_PROPERTY_BECOME_FRONT, UI_ChooseClassKey);
    }
    pMenu->TimingUpdate();
    PropertyKey kSelected = *(PropertyKey*)&g_idMenuChooseClass_SelectedText;
    Element* pSelected = (Element*)pMenu->GetProperty(kSelected, 8, 0, 0).m_pPointer;
    if (!pSelected) {
        UI_SetPartSelectState4(g_pChooseClassFirstEntry, 1);
        pMenu->SetProperty((Property)(unsigned short)g_idMenuChooseClass_SelectedText, (int)g_pChooseClassFirstEntry, 8);
        pSelected = g_pChooseClassFirstEntry;
    }
    UI_ChooseClassSelect(pSelected, 0, 0, 0, pSelected);
    pMenu->PerformLayout(1);
    UI_ScrollPane_UpdateScrollBars(pMenu);
    pMenu = UI_FindMenu(g_idMenuChooseClass);
    if (pMenu && g_pWorldController->m_pMenuController->m_pMenuInputController->m_bChargenClassDone) {
        pMenu->TimingUpdate();
        PropertyKey kOk;
        kOk.m_id = g_idMenuChooseClass_Okbutton;
        Element* pOk = (Element*)pMenu->GetProperty(kOk, 8, 0, 0).m_pPointer;
        pOk->SetText(g_pClassGame->GetSettingText(0x1D));
        pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_ChooseClassOk, 0x20);
        pMenu->PerformLayout(1);
    }
    UI_RequestMenuModeOn(0);
    pMenu->PerformLayout(1);
    pMenu->PerformLayout(1);
}
