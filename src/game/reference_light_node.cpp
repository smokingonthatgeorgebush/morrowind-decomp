// Lighting a cell with a reference's dynamic light. Working names.
#include <game/actor.h>
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/light.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiLight.h>

void __cdecl AttachLightToNode(NiAVObject* pLight, void* pNode, int iRadius, int iFlags, int iUnknown);   // 0x004d2c20

static inline Attachment* FindAttachment(Reference* pReference, int iType) {
    for (Attachment* p = pReference->m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

static inline Cell* GetOwningCell(Reference* pReference) {
    if (pReference->m_pOwningCollection && pReference->m_pOwningCollection->m_pCell) return pReference->m_pOwningCollection->m_pCell;
    return 0;
}

// A light reference, or an actor carrying a torch, lights the cell with its
// own light settings (and starts its looping sound, unless it is already
// playing, when the cell is its own); any
// other reference's light uses fixed settings.
void Reference::AttachDynamicLightToCell(Cell* pCell) {   // 0x004eb7b0
    if (GetDeleted() || GetDisabled()) return;
    Attachment* pLight = FindAttachment(this, ATTACHMENT_LIGHT);
    if (!pLight || !((LightAttachmentData*)pLight->m_pData)->m_spLight || !pCell) return;
    if (m_pBaseObject->m_kObjectType.Get() == 'HGIL') {
        if (pCell == GetOwningCell(this) && m_pBaseObject->GetSound() && !g_pDataHandler->GetSoundPlaying(m_pBaseObject->GetSound(), this)) {
            AudioController* pAudio = g_pWorldController->m_pAudioController;
            g_pDataHandler->AddSound(m_pBaseObject->GetSound(), this, 1, pAudio->m_ucVolumeMaster * pAudio->m_ucVolumeEffects / 250, 1.0f, false, 0);
        }
        ((Light*)m_pBaseObject)->AttachToNode(((LightAttachmentData*)pLight->m_pData)->m_spLight, pCell, 0);
        return;
    }
    Attachment* pActor = FindAttachment(this, ATTACHMENT_ACTOR_DATA);
    if (pActor) {
        MobileActor* pMobile = (MobileActor*)pActor->m_pData;
        if (pMobile && pMobile->IsActor()) {
            EquipmentStack* pTorch = pMobile->m_pTorchSlot;
            if (pTorch) {
                Reference* pReference = this;
                if (pMobile == g_pWorldController->GetMobilePlayer()) pReference = g_pWorldController->GetMobilePlayer()->m_pReference;
                if (pCell == pMobile->GetCell() && pTorch->m_pObject->GetSound() && !g_pDataHandler->GetSoundPlaying(pTorch->m_pObject->GetSound(), pReference)) {
                    AudioController* pAudio = g_pWorldController->m_pAudioController;
                    g_pDataHandler->AddSound(pTorch->m_pObject->GetSound(), pReference, 1, pAudio->m_ucVolumeMaster * pAudio->m_ucVolumeEffects / 250, 1.0f, false, 0);
                }
                ((Light*)pTorch->m_pObject)->AttachToNode(((LightAttachmentData*)pLight->m_pData)->m_spLight, pCell, 1);
                return;
            }
        }
    }
    AttachLightToNode(((LightAttachmentData*)pLight->m_pData)->m_spLight, pCell, 0x200, 0, 0);
}
