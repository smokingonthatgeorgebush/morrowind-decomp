// NOT MATCHING YET (0x005fb5c0): 146 vs 145 bytes (the switch form: 148). The original
// is "sub eax,0; je case0; dec eax; jne ret" with the case-0 body placed after the
// "open game menu" tail that a failed case 0 jumps back to; every if/switch/goto
// layout tried puts the case-0 body first. LoadGameInGame is __stdcall.
// The handler that opens the game menu (options), or loads straight away when the
// last saved game still exists.
#include <game/data_handler.h>
#include <game/tes3_file.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuOptions;                   // 0x007d4f10

void FUN_00594d80();                            // 0x00594d80
int FUN_005f2160();                             // 0x005f2160
bool __stdcall LoadGameInGame(const char* pcPath);          // 0x004c4800

bool UI_EscapeHandler() {
    UI_RequestMenuModeOn(g_idMenuOptions);
    g_pWorldController->m_bFlagEventMenuModeOff = false;
    g_pWorldController->m_bFlagEventMenuModeOn = true;
    g_pWorldController->m_bFlagMenuMode = false;
    FUN_00594d80();
    int iMode = FUN_005f2160();
    if (iMode == 0) {
        TES3File* pFile = g_pDataHandler->m_pNonDynamicData->m_pLastLoadedOrSavedGame;
        if (!pFile || !LoadGameInGame(pFile->m_szFileName)) goto open;
        g_pWorldController->m_bFlagUnknownD7 = true;
        g_pWorldController->m_pMenuController->m_bUnknown3A = true;
        return false;
    }
    if (iMode == 1) {
    open:
        UI_OpenGameMenu(0);
    }
    return false;
}
