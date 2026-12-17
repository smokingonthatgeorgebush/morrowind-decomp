// Options menu: the New button swaps to its idle state (no game running: the click goes to
// the game).
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuOptions;                   // 0x007d4f10
extern UI_ID g_idMenuOptions_Newidlebutton;     // 0x007d4fe6
extern UI_ID g_idMenuOptions_Newoverbutton;     // 0x007d4f28
extern UI_ID g_idMenuOptions_Newpressedbutton;  // 0x007d4f5c

int UI_GetMessageBoxButton();                             // 0x005f2160
void NewGame();                            // 0x005faea0

bool UI_OptionsNewButtonReset() {
    if (!UI_GetMessageBoxButton()) {
        NewGame();
        return true;
    }
    Element* pMenu = UI_FindMenu(g_idMenuOptions);
    Element* pIdle = pMenu->FindChild(g_idMenuOptions_Newidlebutton);
    Element* pOver = pMenu->FindChild(g_idMenuOptions_Newoverbutton);
    Element* pPressed = pMenu->FindChild(g_idMenuOptions_Newpressedbutton);
    bool bHadRequest = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    pIdle->SetFlag57F2(1);
    pOver->SetFlag57F2(0);
    pPressed->SetFlag57F2(0);
    if (!bHadRequest) pMenu->PerformLayout(1);
    return false;
}

// NOT MATCHING YET (0x005fdfa0): the Exit button twin of the function above. The
// original saves esi at the very top (before the 0x005f2160 call) and ebx later; ours
// pushes ebx and esi after the early return (the early-return spill family). Tried:
// Element* declared first, the id cast to unsigned short for UI_RequestMenuModeOff.
