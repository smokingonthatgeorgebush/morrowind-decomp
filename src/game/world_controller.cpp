// TES3 WorldController (global at 0x007c67dc).
#include <windows.h>
#include <mw/common.h>

class MobManager {
public:
    void* FUN_00563cc0();   // the mobile player
};

class WorldController {
public:
    void* GetMobilePlayer();
    void UpdateTiming();
    char m_pad00[0x20];
    DWORD m_uiTimeMs;            // +0x20
    DWORD m_uiLastTimeMs;        // +0x24
    DWORD m_uiFrameStartMs;      // +0x28
    char m_pad2C[0x5C - 0x2C];
    MobManager* m_pMobManager;   // +0x5C
};

void* WorldController::GetMobilePlayer() {
    if (m_pMobManager == NULL) return NULL;
    return m_pMobManager->FUN_00563cc0();
}

void WorldController::UpdateTiming() {
    DWORD uiNow = timeGetTime();
    m_uiTimeMs = uiNow;
    m_uiLastTimeMs = uiNow;
    m_uiFrameStartMs = uiNow;
}
