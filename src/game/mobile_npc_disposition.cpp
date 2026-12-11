// MobileNPC: changing the instance's disposition.
#include <game/mobile.h>
#include <game/npc.h>

void MobileNPC::SetInstanceDisposition(int iDisposition) {
    if (m_pNPCInstance && m_pNPCInstance->IsActorInstance())
        ((NPCInstance*)m_pNPCInstance)->SetDispositionClamped(iDisposition);
}
