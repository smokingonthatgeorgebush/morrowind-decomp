// UI_UpdateLoadingMenu: the progress bar, and a new splash screen every
// five seconds.
#include <game/game.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline float GetDeltaTime() {
    return g_pWorldController->m_fDeltaTime;
}

bool UI_UpdateLoadingMenu(int iProgress) {
    if (UI_SetLoadingProgress(iProgress)) {
        if (g_pGame->m_pLoadScreenManager && g_pGame->m_pLoadScreenManager->m_iState == LOAD_SCREEN_SPLASH) {
            g_pWorldController->UpdateDeltaTime();
            g_fSplashTimer += GetDeltaTime();
            if (g_fSplashTimer > 5.0f) {
                char* pcPath = g_kThreadSafeStringBuffer.Get();
                g_pGame->m_pLoadScreenManager->PickSplash(pcPath, SPLASH_KIND_FLAG_ANY);
                g_pGame->m_pLoadScreenManager->SetSplashImage(pcPath);
                g_fSplashTimer = 0.0f;
            }
        }
        g_pGame->RenderNextFrame(0);
        return true;
    }
    return false;
}
