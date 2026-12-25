// Small handlers of the class message and console menus, and a property
// getter that returns a pointer.
#include <game/ui.h>

extern UI_ID g_idMenuClassMessage;          // 0x007d2dcc
extern UI_ID g_idMenuConsole;               // 0x007d2ecc


bool UI_CloseClassMessageMenu() {
    UI_RequestMenuModeOff(g_idMenuClassMessage);
    UI_ShowClassChoiceMenu();
    Element* pMenu = UI_FindMenu(g_idMenuClassMessage);
    if (pMenu) delete pMenu;
    return true;
}

bool UI_RefreshConsoleMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuConsole);
    if (pMenu) {
        PropertyValue kOff;
        kOff.m_iInteger = (short)0x80BD;
        pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kOff, 0x10);
        UI_ScrollPane_UpdateScrollBars(pMenu);
        PropertyValue kOn;
        kOn.m_iInteger = (short)0x80BE;
        pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kOn, 0x10);
    }
    return true;
}

bool UI_ArrangeOnClickEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {
    if (iData0 == 0x20) UI_ArrangeContentsMenu(pOwner, iEvent, 0, 0, pSource);
    return true;
}

void* Element::GetPointerProperty(int iProperty, int iUnknown1) {
    return GetProperty(iProperty, 8, iUnknown1, 0).m_pPointer;
}

extern UI_ID g_idMenuConsole_current_ref;   // 0x007d2f7c

void SetConsoleReference(void* pReference);

// Refreshes the console when the reference it shows is the one passed.
void UI_RefreshConsoleForReference(void* pReference) {
    Element* pMenu = UI_FindMenu(g_idMenuConsole);
    if (pMenu) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuConsole_current_ref;
        void* pCurrent = pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pCurrent && pCurrent == pReference) SetConsoleReference(pReference);
    }
}
