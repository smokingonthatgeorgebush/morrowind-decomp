// PhysicalObject::GetMobile.
#include <string.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>

MobileObject* PhysicalObject::GetMobile() {
    if (!_stricmp(PhysicalObject::GetObjectID(), "Player")
        || !_stricmp(PhysicalObject::GetObjectID(), "Player1stPerson")
        || !_stricmp(PhysicalObject::GetObjectID(), "PlayerSaveGame")) {
        return (MobileObject*)g_pWorldController->GetMobilePlayer();
    }
    if (IsActorInstance()) {
        if (m_pReferenceToThis) return ((Reference*)m_pReferenceToThis)->GetAttachedMobileObject();
        return 0;
    }
    // The first instance of a base actor: its id cut to 23 characters, then
    // the instance number.
    char* pcID = g_kThreadSafeStringBuffer.Get();
    strcpy(pcID, PhysicalObject::GetObjectID());
    if (strlen(pcID) > 23) memset(pcID + 23, 0, 8);
    strcat(pcID, "00000000");
    PhysicalObject* pInstance = (PhysicalObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcID);
    if (pInstance && pInstance->m_pReferenceToThis) {
        return ((Reference*)pInstance->m_pReferenceToThis)->GetAttachedMobileObject();
    }
    return 0;
}
