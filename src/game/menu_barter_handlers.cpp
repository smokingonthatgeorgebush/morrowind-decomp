// The barter menu's stolen-goods properties (who was stolen from and what),
// and a small handler that forwards a click to the element property setter.
#include <game/ui.h>

extern UI_ID g_idMenuBarter;                    // 0x007d2704
extern UI_ID g_idMenuBarter_stolenobject;       // 0x007d274e
extern UI_ID g_idMenuBarter_npcstolenfrom;      // 0x007d26ae

void UI_OpenSpecializationMenu();   // 0x0061f7c0
void UI_SetSpecializationSpecial(void* pSpecial);   // 0x0061f820
void UpdateTextSelectColorForState(Element* pElement, Property eProperty, int iA, int iB, Element* pSource);

void* UI_GetBarterStolenObject() {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuBarter_stolenobject;
        return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    }
    return 0;
}

void* UI_GetBarterNpcStolenFrom() {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuBarter_npcstolenfrom;
        return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    }
    return 0;
}

void UI_ClearBarterStolenObject() {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyValue kZero;
        kZero.m_iInteger = 0;
        pMenu->SetProperty(g_idMenuBarter_stolenobject, kZero, 1);
    }
}

void UI_ClearBarterNpcStolenFrom() {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyValue kZero;
        kZero.m_iInteger = 0;
        pMenu->SetProperty(g_idMenuBarter_npcstolenfrom, kZero, 1);
    }
}

bool UI_ClickForwardEvent(Element* pElement, int iB, int iC, int iD, int iE) {
    if (pElement) {
        UI_OpenSpecializationMenu();
        UI_SetSpecializationSpecial((void*)iE);
        UpdateTextSelectColorForState(pElement, (Property)0xFFFF8032, 0, 0, pElement);
    }
    return true;
}
