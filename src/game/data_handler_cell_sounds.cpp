// The looping sounds of a newly loaded cell.
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <game/object_type.h>

// The cell's lists in this function's order: persistent, temporary, actors.
static inline ReferenceList* GetSoundList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return pCell->GetTemporaryRefs();
    case 2: return &pCell->m_kActors;
    }
    return 0;
}

void DataHandler::StartCellLoopSounds(Cell* pCell) {
    for (int i = 0; i < 3; i++) {
        ReferenceList* pList = GetSoundList(pCell, i);
        if (!pList) continue;
        for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
            BaseObject* pBase = pReference->m_pBaseObject;
            switch (pBase->m_kObjectType.Get()) {
            case OBJECT_TYPE_LIGHT:
                if (pBase->GetSound()) {
                    g_pDataHandler->AddSound(pBase->GetSound(), pReference, 1,
                             g_pWorldController->m_pAudioController->m_ucVolumeEffects
                                 * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250,
                             1.0f, false, 0);
                }
                break;
            case OBJECT_TYPE_CREATURE:
            case OBJECT_TYPE_NPC: {
                MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
                if (!pMobile) break;
                EquipmentStack* pTorch = ((MobileActor*)pReference->GetAttachedMobileObject())->m_pTorchSlot;
                if (pTorch && pTorch->m_pObject->GetSound()) {
                    g_pDataHandler->AddSound(pTorch->m_pObject->GetSound(), pReference, 1,
                             g_pWorldController->m_pAudioController->m_ucVolumeEffects
                                 * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250,
                             1.0f, false, 0);
                }
                break;
            }
            }
        }
    }
}
