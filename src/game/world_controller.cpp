// TES3 WorldController (global at 0x007c67dc).
#include <mw/common.h>

class MobManager {
public:
    void* FUN_00563cc0();   // the mobile player
};

class WorldController {
public:
    void* GetMobilePlayer();
    char m_pad00[0x5C];
    MobManager* m_pMobManager;   // +0x5C
};

void* WorldController::GetMobilePlayer() {
    if (m_pMobManager == NULL) return NULL;
    return m_pMobManager->FUN_00563cc0();
}
