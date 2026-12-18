// Character generation: the class choice menu's close handlers and the
// class-selection handlers (the clicked icon's value is passed on).
#include <game/ui.h>

extern UI_ID g_idMenuClassChoice;           // 0x007d2ce0
extern UI_ID g_idMenuChooseClass_Special;   // 0x007d2bd0
extern UI_ID g_idMenuChooseClass_Favorite;  // 0x007d2b48

void UI_RefreshRaceSexMenu();
void __cdecl UI_OpenChooseClassMenu();   // 0x005afa00
void UI_OpenCreateClassMenu();
void BuildSkillTooltip(int iValue);
void UI_ShowSkillHelp(int iValue);
void UI_ShowSpecializationHelp(int iValue);

bool UI_ClassChoiceCloseA(Element* pSource) {
    if (pSource) {
        UI_RefreshRaceSexMenu();
        Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ClassChoiceCloseB(Element* pSource) {
    if (pSource) {
        UI_CloseQuestionAnswerMenu();
        Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ClassChoiceCloseC(Element* pSource) {
    if (pSource) {
        UI_OpenChooseClassMenu();
        Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ClassChoiceCloseD(Element* pSource) {
    if (pSource) {
        UI_OpenCreateClassMenu();
        Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ChooseClassSpecialA(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuChooseClass_Special;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    BuildSkillTooltip(iValue);
    return true;
}

bool UI_ChooseClassFavorite(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuChooseClass_Favorite;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    UI_ShowSkillHelp(iValue);
    return true;
}

bool UI_ChooseClassSpecialB(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuChooseClass_Special;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    UI_ShowSpecializationHelp(iValue);
    return true;
}

extern UI_ID g_idMenuCreateClass_skill;         // 0x007d31a6
extern UI_ID g_idMenuCreateClass_Special;       // 0x007d31a8
extern UI_ID g_idMenuCreateClass_attriubte;     // 0x007d323c

// The class creation menu's pickers: pass on the clicked icon's value and
// retire the help menu.
bool UI_CreateClassSkillEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey;
    kKey.m_id = g_idMenuCreateClass_skill;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    BuildSkillTooltip(iValue);
    UI_ExpireHelpMenu();
    return true;
}

bool UI_CreateClassAttributeEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuCreateClass_attriubte;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    UI_ShowSkillHelp(iValue);
    UI_ExpireHelpMenu();
    return true;
}

bool UI_CreateClassSpecialEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuCreateClass_Special;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    UI_ShowSpecializationHelp(iValue);
    return true;
}
