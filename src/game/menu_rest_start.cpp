// Starting to sleep or wait from the rest menu: the menu goes, the game is
// auto-saved and the screen fades. Function names are working names.
#include <game/data_handler.h>
#include <game/fader.h>
#include <game/game.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char* pcSection,
    const char* pcKey, const char* pcDefault, char* pcBuffer, unsigned long uiSize, const char* pcFile);

extern UI_ID g_idMenuRestWait;                      // 0x007d5b90
extern UI_ID g_idMenuRestWait_hours;                // 0x007d5a5c
extern UI_ID g_idMenuMessage;                       // 0x007d492c
extern char g_acAutoSaveName[0x64];                 // 0x007d5aa4: working name
extern bool g_bAutoSaveNameRead;                    // 0x007d5bbc: working name
extern char g_acUnknown7D5C44[];                    // 0x007d5c44
void DebugTrace(...);                               // 0x006e9a00
void UI_ShowQuestionBox(const char* pcText, const char* pcYes, ...);   // 0x005f1aa0
void __cdecl FUN_00634b90(int bSleep);              // 0x00634b90

int __cdecl UI_HoursUntilHealed();                  // 0x0060f900: working name

struct SaveGameData {
    bool SaveGame(const char* pcFileName, const char* pcName);   // 0x004c4250: working name
};
struct RestPosition {
    float x, y, z;
    RestPosition(const NiPoint3& kFrom) : x(kFrom.x), y(kFrom.y), z(kFrom.z) {}
};
struct RestingPlayer {
    void SetRestPosition(RestPosition kPosition);       // 0x00611200: working name
};

#define START_RESTING(NAME, bResting, iSleep) \
bool NAME() { \
    Element* pRest = UI_FindMenu(g_idMenuRestWait); \
    PropertyKey kHours = *(PropertyKey*)&g_idMenuRestWait_hours; \
    int iHours = pRest->GetProperty(kHours, 1, 0, 0).m_iInteger; \
    Element* pMenu = UI_FindMenu(g_idMenuRestWait); \
    if (pMenu) { \
        DebugTrace(pMenu, UI_GetIDName(g_idMenuRestWait)); \
        delete pMenu; \
    } \
    g_pGame->RenderNextFrame(1); \
    if (g_pWorldController->m_bQuickSaveWhenResting && g_pWorldController->m_pGvarCharGenState->m_fValue == -1.0f) { \
        if (!g_bAutoSaveNameRead) { \
            GetPrivateProfileStringA("SaveNames", "autosave", "autosave", g_acAutoSaveName, 0x64, ".\\Morrowind.ini"); \
            g_bAutoSaveNameRead = true; \
        } \
        if (!((SaveGameData*)g_pDataHandler->m_pNonDynamicData)->SaveGame(g_acAutoSaveName, g_acAutoSaveName) && \
            !UI_FindMenu(g_idMenuMessage)) { \
            UI_ShowQuestionBox(g_acUnknown7D5C44, (const char*)g_pWorldController->GetGameSettingValue(0x1A), 0); \
        } \
    } \
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer(); \
    if (!pPlayer->bResting) { \
        pPlayer->bResting = true; \
    } \
    g_pWorldController->m_pTransitionFader->FadeOut(0.5f); \
    g_pWorldController->GetMobilePlayer()->m_iRestHoursRemaining = iHours; \
    ((RestingPlayer*)g_pWorldController->GetMobilePlayer())->SetRestPosition( \
        *g_pWorldController->GetMobilePlayer()->GetReferencePosition()); \
    FUN_00634b90(iSleep); \
    return true; \
}

START_RESTING(UI_StartSleeping, m_bSleeping, 1)   // 0x00610490
START_RESTING(UI_StartWaiting, m_bWaiting, 0)   // 0x006107d0

bool UI_StartRestingUntilHealed() {   // 0x00610640
    int iHours = UI_HoursUntilHealed();
    if (iHours < 1) iHours = 1;
    if (g_pWorldController->m_bQuickSaveWhenResting && g_pWorldController->m_pGvarCharGenState->m_fValue == -1.0f) {
        if (!g_bAutoSaveNameRead) {
            GetPrivateProfileStringA("SaveNames", "autosave", "autosave", g_acAutoSaveName, 0x64, ".\\Morrowind.ini");
            g_bAutoSaveNameRead = true;
        }
        if (!((SaveGameData*)g_pDataHandler->m_pNonDynamicData)->SaveGame(g_acAutoSaveName, g_acAutoSaveName) &&
            !UI_FindMenu(g_idMenuMessage)) {
            UI_ShowQuestionBox(g_acUnknown7D5C44, (const char*)g_pWorldController->GetGameSettingValue(0x1A), 0);
        }
    }
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    if (!pPlayer->m_bSleeping) {
        pPlayer->m_bSleeping = true;
    }
    g_pWorldController->m_pTransitionFader->FadeOut(0.5f);
    g_pWorldController->GetMobilePlayer()->m_iRestHoursRemaining = iHours;
    ((RestingPlayer*)g_pWorldController->GetMobilePlayer())->SetRestPosition(
        *g_pWorldController->GetMobilePlayer()->GetReferencePosition());
    FUN_00634b90(1);
    Element* pMenu = UI_FindMenu(g_idMenuRestWait);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuRestWait));
        delete pMenu;
    }
    g_pGame->RenderNextFrame(1);
    return true;
}
