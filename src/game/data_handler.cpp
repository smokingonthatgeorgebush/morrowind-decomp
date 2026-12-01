// TES3::DataHandler: temporary sounds, debug displays and load progress.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/world_controller.h>
#include <game/sound.h>
#include <game/audio_controller.h>
#include <game/animation_data.h>
#include <game/debug.h>
#include <game/reference.h>
#include <ni/NiWireframeProperty.h>

Sound* DataHandler::AddSoundById(const char* pcID, Reference* pReference, int iPlaybackFlags, unsigned char ucVolume, float fPitch, int) {
    if (pReference && pReference->m_kObjectType.Get() != 0x52464552 /* REFR */) {
        ReportWarning("Trying to AddTmpSound with invalid reference!");
        return 0;
    }
    NonDynamicData* pNonDynamicData = g_pDataHandler->m_pNonDynamicData;
    Sound* pSound = pNonDynamicData->FindSound(pcID);
    if (pSound) AddSound(pSound, pReference, iPlaybackFlags, ucVolume, fPitch, false, 0);
    return pSound;
}

GameSetting* DataHandler::GetGameSetting(int iID) {
    if (!m_pNonDynamicData) return 0;
    return m_pNonDynamicData->m_ppGameSettings[iID];
}

void DataHandler::SetActorCollisionBoxesDisplay(bool bShow, bool bWireframe) {
    m_bShowActorDrawBounds = bShow;
    g_pDataHandler->m_pNonDynamicData->m_spCollisionWireframeProperty->SetWireframe(bWireframe);
    FUN_0048dd10(m_pWorldObjectRoot);
    FUN_0048dd10(m_pWorldPickObjectRoot);
}

// Only exteriors have borders: the loaded cells of the 3x3 grid.
void DataHandler::SetDisplayCellBorders(bool bShow) {
    if (m_bShowCellBorders != bShow) {
        m_bShowCellBorders = bShow;
        if (m_pNonDynamicData && !m_pCurrentInteriorCell) {
            for (int y = 0; y < 3; y++) {
                for (int x = 0; x < 3; x++) {
                    ExteriorCellData* pData = m_apExteriorCellData[y * 3 + x];
                    if (pData->m_iLoadingState == 1 && pData->m_pCell) {
                        CellBorderHost* pBorders = pData->m_pCell->FUN_004e2790();
                        if (pBorders) pBorders->FUN_004ce0e0(m_bShowCellBorders);
                    }
                }
            }
        }
    }
}

void DataHandler::IncrementLoadedRecords(int iCount) {
    if (!m_bLoadingDone) m_uiLoadedRecords += iCount;
}

float DataHandler::GetTotalLoadedRecordsFraction() {
    if (m_bLoadingDone || !m_uiTotalRecords) return -1.0f;
    float fFraction = (float)m_uiLoadedRecords / m_uiTotalRecords;
    if (fFraction < 0.0f) return 0.0f;
    if (fFraction > 1.0f) return 1.0f;
    return fFraction;
}

SoundEvent* DataHandler::GetSoundPlaying(Sound* pSound, Reference* pReference) {
    if (!pSound) return 0;
    m_pCriticalSectionAudioEvents->Enter("TES::GetSoundPlaying");
    IteratedList::Node* p;
    for (p = m_pSoundEvents->GetFirst(); p; p = m_pSoundEvents->GetNext()) {
        SoundEvent* pEvent = (SoundEvent*)p->m_pData;
        if (pEvent && pEvent->m_pSound == pSound && (!pReference || pEvent->m_pReference == pReference)) {
            m_pCriticalSectionAudioEvents->Leave();
            return pEvent;
        }
    }
    for (p = m_pTempSoundEvents->GetFirst(); p; p = m_pTempSoundEvents->GetNext()) {
        SoundEvent* pEvent = (SoundEvent*)p->m_pData;
        if (pEvent && pEvent->m_pSound == pSound && (!pReference || pEvent->m_pReference == pReference)) {
            m_pCriticalSectionAudioEvents->Leave();
            return pEvent;
        }
    }
    m_pCriticalSectionAudioEvents->Leave();
    return 0;
}

void DataHandler::RemoveSound(Sound* pSound, Reference* pReference) {
    m_pCriticalSectionAudioEvents->Enter("TES::RemoveSound");
    IteratedList::Node* p;
    for (p = m_pLightSoundEvents->GetFirst(); p; p = m_pLightSoundEvents->GetNext()) {
        SoundEvent* pEvent = (SoundEvent*)p->m_pData;
        if (pEvent->m_pReference == pReference && (!pSound || pEvent->m_pSound == pSound)) {
            if (pEvent->m_pSoundBuffer) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSoundBuffer);
                m_pLightSoundEvents->RemoveData(pEvent);
                g_pWorldController->m_pAudioController->ReleaseSoundBuffer(pEvent->m_pSoundBuffer);
            } else if (pEvent->m_pSound) {
                m_pLightSoundEvents->RemoveData(pEvent);
                pEvent->m_pSound->Release(0);
            } else {
                m_pLightSoundEvents->RemoveData(pEvent);
            }
            delete pEvent;
        }
    }
    for (p = m_pSoundEvents->GetFirst(); p; p = m_pSoundEvents->GetNext()) {
        SoundEvent* pEvent = (SoundEvent*)p->m_pData;
        if ((!pSound || pEvent->m_pSound == pSound) && pEvent->m_pReference == pReference) {
            if (pEvent->m_pReference && pEvent->m_pReference->GetAttachedAnimationData()) {
                pEvent->m_pReference->GetAttachedAnimationData()->SetLipsyncLevel(-1.0f);
            }
            pEvent->m_pSound->Stop();
            m_pSoundEvents->RemoveData(pEvent);
            delete pEvent;
        }
    }
    for (p = m_pTempSoundEvents->GetFirst(); p; p = m_pTempSoundEvents->GetNext()) {
        SoundEvent* pEvent = (SoundEvent*)p->m_pData;
        if (pEvent->m_pReference == pReference) {
            if (pEvent->m_pReference && pEvent->m_pReference->GetAttachedAnimationData()) {
                pEvent->m_pReference->GetAttachedAnimationData()->SetLipsyncLevel(-1.0f);
            }
            if (pEvent->m_pSoundBuffer && (g_pWorldController->m_pAudioController->GetSoundBufferStatus(pEvent->m_pSoundBuffer) & 1)) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSoundBuffer);
            }
            m_pTempSoundEvents->RemoveData(pEvent);
            g_pWorldController->m_pAudioController->ReleaseSoundBuffer(pEvent->m_pSoundBuffer);
            delete pEvent;
        }
    }
    m_pCriticalSectionAudioEvents->Leave();
}
