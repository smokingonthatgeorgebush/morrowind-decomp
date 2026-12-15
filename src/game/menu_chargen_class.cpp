// Character generation: the class choice menu's close handlers and the
// class-selection handlers (the clicked icon's value is passed on).
#include <game/ui.h>

extern UI_ID g_idMenuClassChoice;           // 0x007d2ce0
extern UI_ID g_idMenuChooseClass_Special;   // 0x007d2bd0
extern UI_ID g_idMenuChooseClass_Favorite;  // 0x007d2b48

void FUN_0060bcb0();
void FUN_005afa00();
void FUN_005ba6a0();
void FUN_006297f0(int iValue);
void FUN_00629cc0(int iValue);
void FUN_0061f9c0(int iValue);

bool UI_ClassChoiceCloseA(Element* pSource) {
    if (pSource) {
        FUN_0060bcb0();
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
        FUN_005afa00();
        Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ClassChoiceCloseD(Element* pSource) {
    if (pSource) {
        FUN_005ba6a0();
        Element* pMenu = UI_FindMenu(g_idMenuClassChoice);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool UI_ChooseClassSpecialA(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuChooseClass_Special;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    FUN_006297f0(iValue);
    return true;
}

bool UI_ChooseClassFavorite(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuChooseClass_Favorite;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    FUN_00629cc0(iValue);
    return true;
}

bool UI_ChooseClassSpecialB(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuChooseClass_Special;
    int iValue = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
    FUN_0061f9c0(iValue);
    return true;
}
