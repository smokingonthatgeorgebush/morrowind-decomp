// The dialogue menu (MenuDialog, 0x005be5b0-0x005c0956).
#include <game/debug.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuDialog_perm_disposition;
extern UI_ID g_idMenuDialog_temp_disposition;
void UI_UpdateDialogDisposition();   // 0x005c0780

void CloseDialogueMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (pMenu) {
        UI_SaveMenuPosition(pMenu, 0);
        UI_RequestMenuModeOff(g_idMenuDialog);
        DebugTrace();
        DebugTrace(pMenu, UI_GetIDName(g_idMenuDialog));
        delete pMenu;
    }
}

// The actor the player is talking to.
MobileActor* UI_GetServiceActor() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (!pMenu) return 0;
    PropertyKey kProperty;
    kProperty.m_id = g_idPartHyperText_actor;
    return (MobileActor*)pMenu->GetProperty(kProperty, 8, 0, 0).m_pPointer;
}

void UI_SelectDialogueMenuTopic(const char* pcText) {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    UI_SelectDialogueTopic(pMenu, pcText);
}

bool UI_WasDialogMenuVisible() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (!pMenu) return false;
    return pMenu->m_bVisibleAtLastUpdate;
}

void ShowDialogueMessage(const char* pcText, int iUnknown1, int iUnknown2) {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    UI_CreateResponseText(pMenu, pcText, iUnknown1, iUnknown2);
}

void ShowDialogueTopicMessage(const char* pcText, void* pDialogue, int iUnknown1, int iUnknown2) {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    PropertyValue kValue;
    kValue.m_pPointer = pDialogue;
    pMenu->SetProperty(g_idPartHyperText_dialog, kValue, 8);
    UI_CreateResponseText(pMenu, pcText, iUnknown1, iUnknown2);
}

// Clamps the delta to +-100, adds it to the menu property and returns it.
int UI_PermanentDispositionMod(int iDelta) {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (!pMenu) return 0x80000001;
    // The original loads the id as a 4-byte property key.
    int iProperty = *(int*)&g_idMenuDialog_perm_disposition;
    int iValue = pMenu->GetProperty(iProperty, 1, 0, 0).m_iInteger;
    if (iDelta <= 100) {
        if (iDelta < -100) iDelta = -100;
    } else {
        iDelta = 100;
    }
    iValue += iDelta;
    pMenu->SetProperty(g_idMenuDialog_perm_disposition, iValue, 1);
    UI_UpdateDialogDisposition();
    return iValue;
}

// Same clamp and return as the permanent version, against the temporary
// disposition property.
int UI_TemporaryDispositionMod(int iDelta) {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (!pMenu) return 0x80000001;
    int iProperty = *(int*)&g_idMenuDialog_temp_disposition;
    int iValue = pMenu->GetProperty(iProperty, 1, 0, 0).m_iInteger;
    if (iDelta <= 100) {
        if (iDelta < -100) iDelta = -100;
    } else {
        iDelta = 100;
    }
    iValue += iDelta;
    pMenu->SetProperty(g_idMenuDialog_temp_disposition, iValue, 1);
    UI_UpdateDialogDisposition();
    return iValue;
}

void UI_ReenableMenuDialog() {
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (pMenu) {
        bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        g_pWorldController->m_pMenuController->m_idMenuModeRequest = g_idMenuDialog;
        pMenu->SetVisible(true);
        if (!bWaiting) pMenu->PerformLayout(1);
    }
}
