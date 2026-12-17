// Refresh handlers of the dialog, inventory and map menus, and the dialog
// menu's answer getter.
#include <game/ui.h>

extern UI_ID g_idMenuDialog;                // 0x007d3442
extern UI_ID g_idMenuDialog_answer;         // 0x007d3420
extern UI_ID g_idMenuInventory;             // 0x007d3988
extern UI_ID g_idMenuMap;                   // 0x007d45f2

void UI_RefreshMapMenu();
void UI_SaveMenuPosition(Element* pMenu, int iUnknown);

// The answer picked in the dialog menu, or -1 when there is none.
int UI_GetDialogAnswer() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (pMenu) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuDialog_answer;
        int iAnswer = pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
        if (iAnswer >= 0) return iAnswer;
    }
    return -1;
}

void UI_RefreshDialogMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (pMenu) {
        bool bUpdatePending = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        pMenu->SetFlag57F2(0);
        if (!bUpdatePending) pMenu->PerformLayout(1);
    }
}

void UI_ShowInventoryMenuQuietly(int iA, int iB, int iC, int iD, int iE) {
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu) {
        bool bUpdatePending = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        pMenu->HideWithEvent(false);
        if (!bUpdatePending) pMenu->PerformLayout(1);
    }
}

void UI_RefreshMapMenuIfOpen() {
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    if (!pMenu) {
        UI_RefreshMapMenu();
        return;
    }
    pMenu->TimingUpdate();
    pMenu->SetFlag57F2(1);
    pMenu->PerformLayout(1);
    UI_SaveMenuPosition(pMenu, 0);
}


bool UI_MapMenuToggleEvent(Element* pMenu) {
    PropertyValue kOff;
    kOff.m_iInteger = (short)0x80BD;
    pMenu->SetProperty((Property)0xFFFF8046, kOff, 0x10);
    if (UI_UpdateMapMarkers(pMenu, 0)) pMenu->PerformLayout(1);
    PropertyValue kOn;
    kOn.m_iInteger = (short)0x80BE;
    pMenu->SetProperty((Property)0xFFFF8046, kOn, 0x10);
    return true;
}

bool UI_MapMenuUpdateEvent(Element* pMenu) {
    bool bUpdatePending = pMenu->m_iUpdateReqTimestamp != 0;
    if (bUpdatePending) {
        pMenu->PerformLayout(1);
        pMenu->TimingUpdate();
    }
    bool bChanged = UI_UpdateMapMarkers(pMenu, 1);
    if (!bUpdatePending && bChanged) pMenu->PerformLayout(1);
    return true;
}
