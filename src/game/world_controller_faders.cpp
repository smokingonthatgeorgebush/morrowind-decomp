// WorldController: the screen faders and the open map. Function names are
// working names.
#include <game/data_handler.h>
#include <game/fader.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_UpdateMapNotes();                           // 0x005e99c0: working name

void WorldController::UpdateScreenFaders() {   // 0x00411750
    if (m_pTransitionFader) {
        m_pTransitionFader->UpdateForFrame();
    }
    if (m_pHitFader) {
        if ((m_pMobManager && m_pMobManager->GetMobilePlayer() &&
             (!m_pMobManager ? 0 : m_pMobManager->GetMobilePlayer())->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) ||
            (g_pDataHandler && g_pDataHandler->m_pNonDynamicData && g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading)) {
            m_pHitFader->FinishFade();
        }
        m_pHitFader->UpdateForFrame();
    }
}

void WorldController::FlashHitFader(float fUnused) {   // 0x004117d0
    if (m_pHitFader) {
        m_pHitFader->FadeIn(0.5f, 0);
    }
}

void WorldController::RefreshMapMenu() {   // 0x00420400
    if (UI_FindMenu(g_idMenuMap)) {
        UI_UpdateMapNotes();
    }
}
