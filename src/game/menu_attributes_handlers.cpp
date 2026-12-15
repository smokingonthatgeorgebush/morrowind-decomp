// Small handlers of the attributes (character generation), alchemy, barter and
// birth sign menus.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuAttributes;                // 0x007d2388
extern UI_ID g_idMenuAttributes_Attributes;     // 0x007d23ba
extern UI_ID g_idMenuAttributes_Type;           // 0x007d244c
extern UI_ID g_idMenuAlchemy;                   // 0x007d225c
extern UI_ID g_idMenuAlchemy_potion_name;       // 0x007d22b6
extern UI_ID g_idMenuBarter;                    // 0x007d2704
extern UI_ID g_idMenuBarter_ObjectRefr;         // 0x007d284e
extern UI_ID g_idMenuBirthSign;                 // 0x007d2908

void FUN_0059f3d0(Element* pMenu);
void FUN_005b0870();

void UI_OpenAttributesMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuAttributes);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuAttributes);
        FUN_0059f3d0(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00727b50, 0x20);
    pMenu->PerformLayout(1);
}

void UI_SetAttributesMenuValues(int iAttributes, int iType) {
    Element* pMenu = UI_FindMenu(g_idMenuAttributes);
    if (pMenu) {
        pMenu->SetProperty(g_idMenuAttributes_Attributes, iAttributes, 8);
        pMenu->SetProperty(g_idMenuAttributes_Type, iType, 8);
    }
}

bool UI_CloseAttributesMenu(Element* pSource) {
    if (pSource) {
        Element* pMenu = UI_FindMenu(g_idMenuAttributes);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_FocusAlchemyPotionName() {
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    if (!pMenu) return false;
    Element* pField = pMenu->FindChild(g_idMenuAlchemy_potion_name);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pField;
    return true;
}

void UI_SetBarterObjectRefr(int iObjectRefr) {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) pMenu->SetProperty(g_idMenuBarter_ObjectRefr, iObjectRefr, 8);
}

bool UI_CloseBirthSignMenu(Element* pSource) {
    if (pSource) {
        FUN_005b0870();
        Element* pMenu = UI_FindMenu(g_idMenuBirthSign);
        if (pMenu) delete pMenu;
    }
    return true;
}
