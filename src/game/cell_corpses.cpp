// Whether a corpse is due to be cleared or respawned.
#include <game/actor.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

int GetCorpseState(MobileActor* pActor, float fHoursPassed, bool bIncludeLeveled) {
    int iState = CORPSE_KEEP;
    if (pActor && pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) {
        if (bIncludeLeveled || !pActor->m_pReference->GetLeveledBaseReference()) {
            Actor* pBase = pActor->GetActorBase();
            if (!pBase->GetPersistent()) {
                float fHoursDead = fHoursPassed - pActor->m_kActionData.m_usLastBarterHoursPassed;
                if (pBase->IsRespawn()) {
                    if (g_pWorldController->GetFloatGameSetting(GMST_fCorpseRespawnDelay) < fHoursDead) iState = CORPSE_RESPAWN;
                } else {
                    if (g_pWorldController->GetFloatGameSetting(GMST_fCorpseClearDelay) < fHoursDead) iState = CORPSE_CLEAR;
                }
            }
        }
    }
    return iState;
}

int Cell::UpdateCorpses() {
    int iCount = 0;
    if (g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) return 0;
    float fHours = g_pWorldController->m_pGvarDaysPassed->GetFloatValue() * 24.0f
        + g_pWorldController->m_pGvarGameHour->GetFloatValue();
    Reference* pReference;
    for (pReference = m_kActors.GetHead(); pReference; pReference = m_kActors.GetNext(pReference)) {
        MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
        switch (GetCorpseState(pMobile, fHours, false)) {
        case CORPSE_RESPAWN:
            pReference->ResetVisualNode(false);
            pMobile->Resurrect(true);
            iCount++;
            break;
        case CORPSE_CLEAR:
            pReference->ResetVisualNode(false);
            pReference->SetDeleted(true);
            iCount++;
            break;
        case CORPSE_KEEP:
            if (!pReference->m_spSceneNode) iCount++;
            break;
        }
    }
    if (m_pMovedReferences) {
        for (IteratedList::Node* pNode = m_pMovedReferences->GetFirst(); pNode; pNode = m_pMovedReferences->GetNext()) {
            CellMovedReference* pMoved = (CellMovedReference*)pNode->m_pData;
            if (!(pMoved->m_ucFlags & 1)) {
                MobileActor* pMobile = (MobileActor*)pMoved->m_pReference->GetAttachedMobileObject();
                switch (GetCorpseState(pMobile, fHours, false)) {
                case CORPSE_RESPAWN:
                    pMoved->m_pReference->ResetVisualNode(false);
                    pMobile->Resurrect(true);
                    iCount++;
                    break;
                }
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        ReferenceList* pList = 0;
        switch (i) {
        case 0:
            pList = &m_kPersistentRefs;
            break;
        case 1:
            pList = &m_kTemporaryRefs;
            break;
        }
        if (pList) {
            for (pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
                if (pReference->m_pBaseObject->m_kObjectType.Get() == 'CVEL') {
                    Reference* pSpawned = pReference->GetLeveledBaseReference();
                    if (pSpawned) {
                        if (!GetCorpseState((MobileActor*)pSpawned->GetAttachedMobileObject(), fHours, true)) continue;
                        pSpawned->ResetVisualNode(false);
                        pSpawned->SetDeleted(true);
                    }
                    pReference->ResetVisualNode(false);
                    pReference->SetLeveledBaseReference(0, true);
                    iCount++;
                }
            }
        }
    }
    return iCount;
}
