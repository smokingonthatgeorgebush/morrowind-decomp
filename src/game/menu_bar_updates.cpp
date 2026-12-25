// The HUD's current magic bar, the dialog's disposition bar and showing the
// alchemy menu.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline void SetFloatProperty(Element* pElement, const UI_ID& idProperty, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    pElement->SetProperty((Property)idProperty, kValue, 2);
}

void UI_UpdateCurrentMagicFillBar(int iCurrent, int iMax, float fRed, float fGreen, float fBlue) {
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (!pMenu) return;
    pMenu->TimingUpdate();
    Element* pBar = pMenu->FindChild(g_idMenuMulti_magic);
    if (iMax > 0) pBar->SetProperty((Property)g_idPartFillbar_max, iMax, 1);
    pBar->SetProperty((Property)g_idPartFillbar_current, iCurrent, 1);
    // Red is set directly and the others through the helper: that is what
    // gives the original's stack slots.
    PropertyValue kRed;
    kRed.m_fFloat = UI_GetColorRed(UI_PROPERTY_MAGIC_FILL_COLOR);
    pBar->SetProperty((Property)g_idPartFillbar_red, kRed, 2);
    SetFloatProperty(pBar, g_idPartFillbar_green, UI_GetColorGreen(UI_PROPERTY_MAGIC_FILL_COLOR));
    SetFloatProperty(pBar, g_idPartFillbar_blue, UI_GetColorBlue(UI_PROPERTY_MAGIC_FILL_COLOR));
}

void UI_UpdateDialogDisposition() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (!pMenu) return;
    Element* pBar = pMenu->FindChild(g_idMenuDialog_disposition);
    if (!pBar) return;
    PropertyKey kKey;
    kKey.m_id = g_idPartHyperText_actor;
    MobileActor* pActor = (MobileActor*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    bool bUpdating = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    int iDisposition = 0;
    if (pActor->m_cActorType == 1) {
        iDisposition = ((MobileNPC*)pActor)->GetDisposition();
        if (iDisposition > 100) iDisposition = 100;
        else if (iDisposition < 0) iDisposition = 0;
    }
    pBar->SetProperty((Property)g_idPartFillbar_current, iDisposition, 1);
    if (!bUpdating) pMenu->PerformLayout(1);
}

void UI_ShowAlchemyMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuAlchemy);
        UI_BuildAlchemyMenu(pMenu);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)&UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)&UI_ScrollStepEvent, 0x20);
    }
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    if (!g_pWorldController->m_bFlagMenuMode) UI_RequestMenuModeOn(0);
    UI_ShowInventoryFor(0, UI_PROPERTY_VISIBILITY_HIDE, 0, 0, 0);
    if (UI_FindMenu(g_idMenuContents)) UI_ArrangeContentsMenu(pMenu, 0, 0, 0, pMenu);
    UI_UpdateAlchemyMenu();
}
