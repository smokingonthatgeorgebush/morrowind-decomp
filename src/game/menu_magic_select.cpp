// The magic selection menu (MenuMagicSelect).
#include <game/ui.h>

void UI_FillMagicSelectMenu(Element* pMenu);   // fills the menu

void UI_ShowMagicSelectMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagicSelect);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuMagicSelect);
        UI_FillMagicSelectMenu(pMenu);
        pMenu->SetVisibleUnlessTrue(1);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    UI_ScrollPane_UpdateScrollBars(pMenu);
}

// Clears the destroy event first, so closing it runs no handler.
void UI_CloseMagicSelectMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagicSelect);
    if (pMenu) {
        PropertyValue kNull;
        kNull.m_iInteger = UI_PROPERTY_NULL;
        pMenu->SetProperty(UI_EVENT_DESTROY, kNull, UI_PROPERTY_TYPE_PROPERTY);
        delete pMenu;
    }
}

bool MenuMagicSelect_OnCancel(Element* pWidget, int iEvent, int iData0, int iData1, Element* pSource) {
    Element* pMenu = UI_FindMenu(g_idMenuMagicSelect);
    if (pMenu && pSource) delete pMenu;
    return true;
}
