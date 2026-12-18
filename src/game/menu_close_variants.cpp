// Small menu close and setter handlers.
#include <game/ui.h>

extern UI_ID g_idMenuRaceSex;                   // 0x007d57c8
extern UI_ID g_idMenuSkills;                    // 0x007d65bc
extern UI_ID g_idMenuTopic;                     // 0x007d75c4
extern UI_ID g_idMenuSpecialization;            // 0x007d6878
extern UI_ID g_idMenuSpecialization_Special;    // 0x007d6844
extern UI_ID g_idMenuRepair;                    // 0x007d596c
extern UI_ID g_idPartButton_state;              // 0x007d78c2
extern bool g_bUnknown7B62C8;                   // 0x007b62c8
extern bool g_bUnknown7D3E16;                   // 0x007d3e16

void UI_OpenNameMenu();   // 0x005f8490

bool UI_CloseRaceSexMenu(Element* pSource) {
    if (pSource) {
        Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
        if (pMenu) {
            UI_SaveMenuPosition(pMenu, 0);
            delete pMenu;
        }
        UI_OpenNameMenu();
    }
    return true;
}

bool UI_CloseSkillsMenuHandler(Element* pSource) {
    if (pSource) {
        Element* pMenu = UI_FindMenu(g_idMenuSkills);
        if (pMenu) {
            UI_SaveMenuPosition(pMenu, 0);
            delete pMenu;
        }
    }
    return true;
}

bool UI_CloseTopicMenuReset() {
    g_bUnknown7B62C8 = false;
    g_bUnknown7D3E16 = false;
    Element* pMenu = UI_FindMenu(g_idMenuTopic);
    if (pMenu) {
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    return true;
}

bool UI_CloseSpecializationMenuHandler(Element* pSource) {
    if (pSource) {
        Element* pMenu = UI_FindMenu(g_idMenuSpecialization);
        if (pMenu) delete pMenu;
    }
    return true;
}

void UI_SetSpecializationSpecial(void* pSpecial) {
    Element* pMenu = UI_FindMenu(g_idMenuSpecialization);
    if (pMenu) pMenu->SetProperty(g_idMenuSpecialization_Special, (int)pSpecial, 8);
}

bool UI_RepairClearEvent() {
    Element* pMenu = UI_FindMenu(g_idMenuRepair);
    PropertyValue kNone;
    kNone.m_iInteger = (short)0x80BD;
    pMenu->SetProperty((Property)0xFFFF8046, kNone, 0x10);
    return true;
}

void UI_SetButtonState2(Element* pButton) {
    PropertyValue kState;
    kState.m_iInteger = 2;
    pButton->SetProperty(g_idPartButton_state, kState, 1);
}

void UI_SetButtonState4(Element* pButton) {
    PropertyValue kState;
    kState.m_iInteger = 4;
    pButton->SetProperty(g_idPartButton_state, kState, 1);
}
