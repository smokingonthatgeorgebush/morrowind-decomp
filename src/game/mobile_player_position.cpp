// MobilePlayer: moving somewhere else outright.
#include <game/actor_animation_controller.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/world_controller.h>

void MobilePlayer::SetPosition(float* pPosition) {   // 0x00568700
    SetActorFlag40(true);
    MobileActor::SetPosition(pPosition);
    m_pPlayerAnimationController->UpdateCameraPosition();
    if (g_pWorldController && g_pWorldController->m_pMobManager && this) g_pWorldController->m_pMobManager->UpdatePlayerCamera();
}
