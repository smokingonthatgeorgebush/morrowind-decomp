// MobileActor::PlayVoiceover.
#include <string.h>
#include <game/actor.h>
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/critical_section.h>
#include <game/data_handler.h>
#include <game/dialogue.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/water_controller.h>
#include <game/world_controller.h>

static inline Actor* GetActorOf(MobileActor* pMobile) { return (Actor*)pMobile->m_pReference->m_pBaseObject; }

// Has the actor say one of its lines for a voice topic, by index. It says
// nothing with its head under water, when it is down or while it is speaking
// already.
bool MobileActor::PlayVoiceover(int iVoice) {   // 0x00528f80
    Dialogue* pDialogue = GetDialogue(DIALOGUE_VOICE, iVoice);
    if (GetCell()->m_uiCellFlags & 2) {
        float fWaterLevel = GetCurrentWaterLevel();
        float fHead = m_pReference->m_kPosition.z;
        if (fHead < fWaterLevel) {
            fHead += g_pWorldController->GetFloatGameSetting(GMST_fSwimHeightScale) * (m_usHeightRescaled * 0.03125f);
            bool bOnlySwims = GetActorOf(this)->CanSwim() && !GetActorOf(this)->CanWalk() && !GetActorOf(this)->CanFly();
            float fLimit = (!bOnlySwims && GetBasePositionIsUnderwater()) ? fWaterLevel + 64.0f : fWaterLevel;
            if (fHead < fLimit) return false;
        }
    }
    if (m_kFatigue.GetCurrent() < 0.0f || IsKnockedDown() || IsKnockedOut() || !pDialogue) return false;
    DialogueInfo* pInfo = pDialogue->GetFilteredInfo(m_pReference->m_pBaseObject, m_pReference, true);
    IteratedList* pEvents = g_pDataHandler->m_pTempSoundEvents;
    g_pDataHandler->m_pCriticalSectionAudioEvents->Enter("Actor::SayDialogueVoice");
    for (IteratedList::Node* p = pEvents->GetFirst(); p; p = pEvents->GetNext()) {
        SoundEvent* pEvent = (SoundEvent*)p->m_pData;
        if (!pEvent->m_pSound && pEvent->m_pReference && pEvent->m_pReference == m_pReference) {
            pInfo = 0;
            break;
        }
    }
    g_pDataHandler->m_pCriticalSectionAudioEvents->Leave();
    if (!pInfo) return false;
    char* pcSoundPath = pInfo->GetSoundPathCondition();
    if (pcSoundPath && strlen(pcSoundPath)) {
        AudioController* pAudio = g_pWorldController->m_pAudioController;
        g_pDataHandler->AddTemporarySound(pcSoundPath, m_pReference, 0, pAudio->m_ucVolumeVoice * pAudio->m_ucVolumeMaster / 250,
                                          1.0f, true, 0);
    }
    if (g_pWorldController->m_bShowSubtitles || pInfo->HasResultScript()) {
        char* pcText = pInfo->GetText();
        if (g_pWorldController->m_bShowSubtitles && pcText && strlen(pcText)) {
            StripHyperlinkMarks(pcText);
            UI_ShowMessageBox(pcText, 0, true);
        }
        if (pInfo->HasResultScript()) pInfo->RunScript(m_pReference);
    }
    m_uiFlags374 |= 1 << iVoice;
    return true;
}
