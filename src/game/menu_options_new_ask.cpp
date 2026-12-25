// Options menu: asks whether to start a new game (or leave without saving) before doing so.
#include <game/ui.h>
#include <game/game.h>
#include <game/mobile.h>
#include <game/global_variable.h>
#include <game/world_controller.h>

bool UI_OptionsNewButtonReset();                // 0x005fcda0
void NewGame();                            // 0x005faea0

bool UI_OptionsNewButton() {
    g_pWorldController->m_pMenuController->PlayMenuClick();
    if (!g_pWorldController->GetMobilePlayer()) g_pGame->InitPlayerAndStartScripts();
    if (g_pWorldController->m_pGvarCharGenState->m_fValue != 0.0f &&
        g_pWorldController->GetMobilePlayer()->m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD) {
        UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sNotifyMessage54),
                     (const char*)g_pWorldController->GetGameSettingValue(GMST_sYes),
                     (const char*)g_pWorldController->GetGameSettingValue(GMST_sNo), 0);
        Element* pMessage = UI_FindMenu(g_idMenuMessage);
        pMessage->SetProperty(g_idMenuMessage_on_result, (int)&UI_OptionsNewButtonReset, 0x20);
        return true;
    }
    NewGame();
    return true;
}
