// Hiding the menus for a full-screen one and bringing them back (0x00596610).
#include <game/ui.h>

void __stdcall UI_HideMenusExcept(UI_ID idKeep) {
    Element* pRoot = g_pUIMainRoot;
    Element** ppEnd = pRoot->m_vChildren.end();
    for (Element** pp = pRoot->m_vChildren.begin(); pp != ppEnd; pp++) {
        if ((*pp)->m_bVisibleAtLastUpdate && (*pp)->m_id != g_idMenuMulti && (*pp)->m_id != idKeep) {
            (*pp)->TimingUpdate();
            PropertyValue kValue;
            kValue.m_eProperty = idKeep;
            (*pp)->SetProperty(UI_PROPERTY_MENU_OWNER_ID, kValue, 0x10);
            (*pp)->SetVisible(false);
            (*pp)->PerformLayout(1);
        }
    }
}

void __stdcall UI_ShowMenusHiddenBy(UI_ID idKeep) {
    Element* pRoot = g_pUIMainRoot;
    Element** ppEnd = pRoot->m_vChildren.end();
    for (Element** pp = pRoot->m_vChildren.begin(); pp != ppEnd; pp++) {
        if ((*pp)->GetProperty(UI_PROPERTY_MENU_OWNER_ID, 0x10, 0, 0).m_eProperty == idKeep) {
            (*pp)->TimingUpdate();
            PropertyValue kNone;
            kNone.m_iInteger = (short)0x80B4;
            (*pp)->SetProperty(UI_PROPERTY_MENU_OWNER_ID, kNone, 0x10);

            (*pp)->SetVisible(true);
            (*pp)->PerformLayout(1);
        }
    }
}
