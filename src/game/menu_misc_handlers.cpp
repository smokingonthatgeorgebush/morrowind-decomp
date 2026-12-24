// Small menu helpers: an integer property getter, the count of open
// character-creation menus, a text-dependent flag and a confirmation prompt.
#include <game/ui.h>
#include <game/world_controller.h>

int Element::GetIntegerProperty(int iProperty, int iUnknown1) {
    return GetProperty(iProperty, 1, iUnknown1, 0).m_iInteger;
}

extern UI_ID g_idMenuNotify1;               // 0x007d4d2c
extern UI_ID g_idMenuNotify2;               // 0x007d4cc8
extern UI_ID g_idMenuNotify3;               // 0x007d4d10
extern UI_ID g_idMenuMulti;                 // 0x007d4ab0
extern UI_ID g_idMenuMulti_sneak_icon;      // 0x007d4a0c
extern UI_ID g_idMenuMessage;               // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;     // 0x007d4964

// How many of the three notification menus are open.
int UI_CountNotifyMenus() {
    int iCount = 0;
    Element* pNotify1 = UI_FindHelpLayerMenu(g_idMenuNotify1);
    Element* pNotify2 = UI_FindHelpLayerMenu(g_idMenuNotify2);
    Element* pNotify3 = UI_FindHelpLayerMenu(g_idMenuNotify3);
    if (pNotify1) iCount = 1;
    if (pNotify2) iCount++;
    if (pNotify3) iCount++;
    return iCount;
}

// Shows the sneak icon when the text is not empty.
void UI_SetMultiSneakIcon(const char* pcText) {
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        Element* pIcon = pMenu->FindChild(g_idMenuMulti_sneak_icon);
        pMenu->TimingUpdate();
        if (pcText && *pcText) pIcon->SetFlag57F2(1);
        else pIcon->SetFlag57F2(0);
    }
}

void UI_ShowQuestionBox(const char* pcText, const char* pcYes, const char* pcNo, int iUnknown);
bool UI_ConfirmEvent5F0C60(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005f0c60

bool UI_AskConfirm5F0C00() {
    UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(0x335),
                       (const char*)g_pWorldController->GetGameSettingValue(0x44),
                       (const char*)g_pWorldController->GetGameSettingValue(0x45), 0);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    pMessage->SetProperty(g_idMenuMessage_on_result, (int)&UI_ConfirmEvent5F0C60, 0x20);
    return true;
}

void UI_LayoutMultiMenu(int iUnknown);

// Sets the flag of one of the multiplayer-style menu's icons, opening the menu
// first if it is not up.
void UI_SetMultiMenuIconFlag(UI_ID idIcon, int iFlag) {
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (!pMenu) {
        UI_LayoutMultiMenu(1);
        pMenu = UI_FindMenu(g_idMenuMulti);
    }
    pMenu->TimingUpdate();
    Element* pIcon = pMenu->FindChild(idIcon);
    pIcon->SetFlag57F2(iFlag);
}
