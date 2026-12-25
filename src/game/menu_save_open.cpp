// Opens the save menu.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSave;                      // 0x007d5c20
extern bool g_bUnknown7D5DD4;                   // 0x007d5dd4

void UI_BuildSaveMenu(Element* pMenu);          // 0x00611350
void UI_FillSaveList();                            // 0x00611d50
void UI_AddNewSaveEntry(int iA, int iB, int iC, int iD, int iE);   // 0x00611950

void UI_OpenSaveMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuSave);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuSave);
        UI_BuildSaveMenu(pMenu);
        g_bUnknown7D5DD4 = false;
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
        pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)&UI_ScrollStepEvent, 0x20);
        PropertyValue kOne;
        kOne.m_fFloat = 1.0f;
        pMenu->SetProperty(UI_PROPERTY_ALPHA, kOne, 2);
    }
    pMenu->TimingUpdate();
    UI_FillSaveList();
    UI_AddNewSaveEntry(0, 0, 0, 0, 0);
    pMenu->PerformLayout(1);
}
