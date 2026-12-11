// Giving a placed actor an instance of its own.
#include <string.h>
#include <game/cell.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/npc.h>
#include <game/reference.h>

// NOT MATCHING YET (0x00496ff0): in the creature branch ours materialises a
// null result in eax before storing esi (1 byte longer); the NPC branch of the
// same shape matches. Casts, locals (including a base object local) and an
// else-if did not change it, nor did inline helpers around either `new`.
Actor* Actor::CreateInstance(Reference* pReference) {
    Actor* pInstance = 0;
    if (GetCloneShared() && pReference) {
        if (pReference->m_pBaseObject->m_kObjectType.Get() == '_CPN') {
            pInstance = new NPCInstance((NPC*)this, pReference);
            if (!_stricmp(Actor::GetObjectID(), "Player")) {
                SetObjectModified(true);
                pInstance->SetID("PlayerSaveGame");
            } else if (!_stricmp(Actor::GetObjectID(), "Player1stPerson")) {
                pInstance->SetID("Player1stPerson");
            }
        } else {
            pInstance = new CreatureInstance((Creature*)this, pReference);
        }
        m_iCloneCount++;
        pReference->m_pBaseObject = pInstance;
        g_pDataHandler->m_pNonDynamicData->m_pObjects->PushBack((Reference*)pInstance);
        ObjectMapContainer* pObjectsById = g_pDataHandler->m_pNonDynamicData->m_pAllObjectsById;
        pObjectsById->Add(pInstance->GetObjectID(), pInstance);
        pInstance->SetObjectModified(true);
        pReference->SetObjectModified(true);
    }
    return pInstance;
}
