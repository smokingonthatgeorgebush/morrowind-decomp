// TES3::WorldController (global at 0x007c67dc): global scripts, the
// recharger, event music, the calendar and frame timing.
#include <stdlib.h>
#include <game/audio_controller.h>
#include <game/global_variable.h>
#include <game/iterated_list.h>
#include <game/mob_manager.h>
#include <game/script.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// The list's cursor is restored, so callers can be iterating it.
void WorldController::AddGlobalScript(Script* pScript, Reference* pReference) {
    IteratedList::Node* pCursor = m_pGlobalScripts->m_pCursor;
    for (IteratedList::Node* p = m_pGlobalScripts->GetFirst(); p; p = m_pGlobalScripts->GetNext()) {
        if (((GlobalScript*)p->m_pData)->m_pScript == pScript) {
            m_pGlobalScripts->m_pCursor = pCursor;
            return;
        }
    }
    m_pGlobalScripts->m_pCursor = pCursor;
    GlobalScript* pGlobal = new GlobalScript;
    pGlobal->m_pScript = pScript;
    pGlobal->m_pReference = pReference;
    m_pGlobalScripts->AddTail(pGlobal);
    pScript->SetObjectModified(true);
}

// If the removed entry was under the cursor, the cursor goes back to the
// start of the list.
void WorldController::RemoveGlobalScript(Script* pScript) {
    IteratedList::Node* pCursor = m_pGlobalScripts->m_pCursor;
    for (IteratedList::Node* p = m_pGlobalScripts->GetFirst(); p; p = m_pGlobalScripts->GetNext()) {
        GlobalScript* pGlobal = (GlobalScript*)p->m_pData;
        if (pGlobal->m_pScript == pScript) {
            m_pGlobalScripts->RemoveData(pGlobal);
            if (pCursor == p) pCursor = m_pGlobalScripts->GetFirst();
            delete pGlobal;
            break;
        }
    }
    m_pGlobalScripts->m_pCursor = pCursor;
}

bool WorldController::IsGlobalScriptRunning(Script* pScript) {
    IteratedList::Node* pCursor = m_pGlobalScripts->m_pCursor;
    for (IteratedList::Node* p = m_pGlobalScripts->GetFirst(); p; p = m_pGlobalScripts->GetNext()) {
        if (((GlobalScript*)p->m_pData)->m_pScript == pScript) {
            m_pGlobalScripts->m_pCursor = pCursor;
            return true;
        }
    }
    m_pGlobalScripts->m_pCursor = pCursor;
    return false;
}

// The two calls (with the reference, or with 0) are merged into one call
// with a branch for its first argument.
void WorldController::ProcessGlobalScripts() {
    if (!(g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SCRIPTS_DISABLED)) {
        for (IteratedList::Node* p = m_pGlobalScripts->GetFirst(); p; p = m_pGlobalScripts->GetNext()) {
            GlobalScript* pGlobal = (GlobalScript*)p->m_pData;
            if (pGlobal->m_pReference) pGlobal->m_pScript->Execute(pGlobal->m_pReference, 0, 0, 0);
            else pGlobal->m_pScript->Execute(0, 0, 0, 0);
        }
    }
}

float WorldController::GetGameHoursPassed() {
    return m_pGvarTimescale->m_fValue * m_fDeltaTime * 0.00027777778f;
}

MobilePlayer* WorldController::GetMobilePlayer() {
    if (m_pMobManager == NULL) return NULL;
    return m_pMobManager->GetMobilePlayer();
}

void WorldController::SetCursorHidden(bool bHidden) {
    if (m_pNodeCursor) {
        m_pNodeCursor->SetAppCulled(bHidden || g_pWorldController->m_bCursorOff);
    }
}

void WorldController::ClearRecharger() {
    for (IteratedList::Node* p = m_pRechargingItems->GetFirst(); p; p = m_pRechargingItems->GetNext()) delete (RechargingItem*)p->m_pData;
    m_pRechargingItems->RemoveAll();
}

// An item is recharged once per enchantment and item data.
void WorldController::RechargerAddItem(Object* pItem, Enchantment* pEnchantment, ItemData* pItemData) {
    for (IteratedList::Node* p = m_pRechargingItems->GetFirst(); p; p = m_pRechargingItems->GetNext()) {
        RechargingItem* pRecharging = (RechargingItem*)p->m_pData;
        if (pRecharging->m_pEnchantment == pEnchantment && pRecharging->m_pItemData == pItemData) return;
    }
    RechargingItem* pRecharging = new RechargingItem;
    pRecharging->m_pEnchantment = pEnchantment;
    pRecharging->m_pItemData = pItemData;
    pRecharging->m_pItem = pItem;
    m_pRechargingItems->AddTail(pRecharging);
}

void WorldController::PlayEventMusic(const char* pcPath, bool bCrossfade) {
    if (m_pAudioController) {
        if (bCrossfade) {
            m_pAudioController->ChangeMusicTrack(pcPath, 1000, m_pAudioController->GetMusicVolume());
        } else {
            m_pAudioController->LoadMusic(pcPath);
            m_pAudioController->PlayMusic();
        }
        m_iMusicSituation = 2;
    }
}

float WorldController::GetSimulationTimestamp() {
    return (g_asCumulativeMonthDays[(int)m_pGvarMonth->m_fValue] + m_pGvarYear->m_fValue * 365.0 + m_pGvarDay->m_fValue) * 24.0 +
           m_pGvarGameHour->m_fValue;
}

void WorldController::UpdateDeltaTime() {
    DWORD uiNow = timeGetTime();
    m_uiSystemTimeMillis = uiNow;
    m_iFramesSinceLastFPSMeasure++;
    if (m_iFramesSinceLastFPSMeasure >= m_iFramesPerFPSMeasure) {
        m_fFramesPerSecond = (float)m_iFramesPerFPSMeasure * 1000.0f /
                             (float)(uiNow - m_uiLastFPSMeasureTimeMillis);
        if (m_fFramesPerSecond < m_fMinFPS) m_fFramesPerSecond = m_fMinFPS;
        if (m_fFramesPerSecond > m_fMaxFPS) m_fFramesPerSecond = m_fMaxFPS;
        m_fLightFlickerSimTicksToSimulate = m_fLightFlickerSimTickRate / m_fFramesPerSecond * 0.25f +
                                            m_fLightFlickerSimTicksSmoothed * 0.75f;
        m_fLightFlickerSimTicksSmoothed = m_fLightFlickerSimTicksToSimulate;
        m_iFramesSinceLastFPSMeasure = 0;
        m_uiLastFPSMeasureTimeMillis = uiNow;
    }
    int iSleepMillis = (int)(1000.0f / m_fMaxFPS - (float)(uiNow - m_uiLastFrameTimeMillis));
    if (iSleepMillis > 0) _sleep(iSleepMillis);
    m_fDeltaTime = (float)(m_uiSystemTimeMillis - m_uiLastFrameTimeMillis) * 0.001f;
    m_uiLastFrameTimeMillis = m_uiSystemTimeMillis;
    if (m_fDeltaTime > 0.2f) m_fDeltaTime = 0.2f;
}

void WorldController::UpdateTiming() {
    DWORD uiNow = timeGetTime();
    m_uiSystemTimeMillis = uiNow;
    m_uiLastFrameTimeMillis = uiNow;
    m_uiLastFPSMeasureTimeMillis = uiNow;
}
