// WorldController: putting the player into the world.
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/fader.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

class NiRefObject;

// small_members.cpp's name for 0x00411dd0, which attaches a property to the
// node it is called on.
class ReceiverOwner {
public:
    void Pass(NiRefObject* pObject);               // 0x00411dd0
};

void WorldController::InitializePlayer() {   // 0x0040f130
    DebugTrace("Initializing Player");
    if (m_pHitFader) m_pHitFader->FinishFade();
    m_pMobManager->AddPlayerToSimulation();
    NiRefObject* pFog = (NiRefObject*)g_pDataHandler->m_pFogProperty;
    MobilePlayer* pPlayer = m_pMobManager->GetMobilePlayer();
    ((ReceiverOwner*)pPlayer->m_pFirstPersonReference->GetSceneGraphNode())->Pass(pFog);
    DebugTrace("Done Initializing Player");
}
