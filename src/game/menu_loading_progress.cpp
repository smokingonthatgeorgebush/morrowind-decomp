// UI_UpdateLoadingMenu: the progress bar and the changing tips.
#include <game/game.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline float GetDeltaTime() {
    return g_pWorldController->m_fDeltaTime;
}

bool UI_UpdateLoadingMenu(int iProgress) {
    if (UI_SetLoadingProgress(iProgress)) {
        if (g_pGame->m_pLoadScreenManager && g_pGame->m_pLoadScreenManager->m_iMode == 2) {
            g_pWorldController->UpdateDeltaTime();
            g_fLoadingTipTimer += GetDeltaTime();
            if (g_fLoadingTipTimer > 5.0f) {
                char* pcTip = g_kThreadSafeStringBuffer.Get();
                g_pGame->m_pLoadScreenManager->GetNextTip(pcTip, 3);
                g_pGame->m_pLoadScreenManager->SetTip(pcTip);
                g_fLoadingTipTimer = 0.0f;
            }
        }
        g_pGame->RenderNextFrame(0);
        return true;
    }
    return false;
}
