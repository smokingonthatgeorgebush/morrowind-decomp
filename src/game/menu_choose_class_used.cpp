// Choose class menu: mark the class as used and close the menu.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuChooseClass;               // 0x007d2b58
extern UI_ID g_idMenuChooseClass_Used;          // 0x007d2bbc
extern bool g_bUnknown7D32D4;                   // 0x007d32d4

bool UI_ChooseClassUsed(Element* pElement) {
    if (pElement) {
        g_bUnknown7D32D4 = false;
        Element* pFound = UI_FindMenu(g_idMenuChooseClass);
        PropertyValue kUsed;
        kUsed.m_iInteger = (short)0x80BD;
        pFound->SetProperty(g_idMenuChooseClass_Used, kUsed, 0x10);
        Element* pMenu = UI_FindMenu(g_idMenuChooseClass);
        if (pMenu) delete pMenu;
        MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
        if (!pInput->m_abUnknownA0[2]) pInput->m_abUnknownA0[2] = true;
        UI_RequestMenuModeOff(0);
    }
    return true;
}

extern UI_ID g_idMenuStatReview;             // 0x007d6f1e
void UI_CloseStatReview();   // 0x0062cda0
bool UI_WrappedPickerEvent(int iA, int iB, int iC, int iD, int iE);   // 0x005a9300
void UI_OpenBirthSignMenu();                            // 0x005aaa20

bool UI_ChooseClassUsedAndForward(Element* pElement, int iB, int iC, int iD, int iE) {
    if (pElement) {
        g_bUnknown7D32D4 = false;
        Element* pFound = UI_FindMenu(g_idMenuChooseClass);
        PropertyValue kUsed;
        kUsed.m_iInteger = (short)0x80BD;
        pFound->SetProperty(g_idMenuChooseClass_Used, kUsed, 0x10);
        Element* pMenu = UI_FindMenu(g_idMenuChooseClass);
        if (pMenu) delete pMenu;
        if (UI_FindMenu(g_idMenuStatReview)) {
            UI_CloseStatReview();
            UI_WrappedPickerEvent((int)pElement, iB, iC, iD, iE);
            return true;
        }
        UI_OpenBirthSignMenu();
    }
    return true;
}
