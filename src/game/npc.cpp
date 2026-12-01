// TES3::NPC: the base NPC record.
#include <game/data_handler.h>
#include <game/npc.h>

bool NPC::IsGuard() {
    if (!g_pGuardClass) g_pGuardClass = g_pDataHandler->m_pNonDynamicData->FindClass("guard");
    return GetClass() == g_pGuardClass ? true : false;
}
