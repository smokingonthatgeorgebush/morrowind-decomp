// ProcessManager's detection and alarm radius checks.
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/world_controller.h>

float GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70: working name

static inline bool IsDead(MobileActor* pMobile) {
    unsigned char ucState = pMobile->m_kActionData.m_ucAnimStateAttack;
    return ucState == ATTACK_STATE_DEAD || ucState == ATTACK_STATE_DYING;
}

bool ProcessManager::DetectByActor(MobileActor* pActor, MobileActor* pTarget) {
    if (pActor && pActor->IsActiveInline() && pTarget && pTarget->IsActiveInline() && !IsDead(pTarget)) {
        if (!g_pDataHandler->m_pCurrentInteriorCell || pActor->GetCell() == pTarget->GetCell()) {
            pActor->m_uiActorFlags &= ~(MOBILE_FLAG_PLAYER_HIDDEN | MOBILE_FLAG_PLAYER_DETECTED);
            float fTargetHeight = pTarget->m_fHeight;
            float fHeight = pActor->m_fHeight;
            if (CanSee(pActor->GetReferencePosition(), fHeight, pTarget->GetReferencePosition(), fTargetHeight)) {
                return RollDetection(pActor, pTarget, 0);
            }
        }
    }
    return false;
}

void ProcessManager::CheckAlarmRadius(MobileActor* pActor, IteratedList* pResults) {
    if (pActor && pActor->IsActiveInline()) {
        m_kCriticalSection.Enter("ProcessManager::CheckRadius");
        IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
        for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = m_kAIPlanners.GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
            if (pPlanner) {
                MobileActor* pMobile = pPlanner->m_pMobileActor;
                if (pMobile && pMobile->IsActiveInline() && pMobile->m_cActorType != 0 && pMobile != pActor) {
                    float fRadius = g_pWorldController->GetFloatGameSetting(GMST_fAlarmRadius);
                    if (!g_pDataHandler->m_pCurrentInteriorCell || pActor->GetCell() == pMobile->GetCell()) {
                        if (GetDistance(pActor->GetReferencePosition(), pMobile->GetReferencePosition()) <= fRadius) {
                            pResults->AddTail(pPlanner);
                        }
                    }
                }
            }
        }
        m_kAIPlanners.m_pCursor = pCursor;
        m_kCriticalSection.Leave();
    }
}

// NOT MATCHING YET (0x00570a60): 508 bytes against 512. The original keeps the
// planner list's address in ebx, ours works it out each time. Tried a pointer or
// reference to the list, helpers for the steps, and other loops.
bool ProcessManager::DetectPresence(MobileActor* pActor, bool bNotCreatures) {   // 0x00570a60
    if (pActor && pActor->IsActiveInline() && pActor->m_cActorType != 0) {
        m_kCriticalSection.Enter("ProcessManager::DetectPresence(Actor*)");
        IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
        for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = m_kAIPlanners.GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
            if (!pPlanner) continue;
            MobileActor* pMobile = pPlanner->m_pMobileActor;
            if (pMobile && pMobile != pActor && pMobile->IsActiveInline() && !pActor->GetFriendlyActorList()->Contains(pMobile)) {
                if (bNotCreatures && pMobile->m_cActorType == 0) continue;
                if (DetectByActor(pMobile, pActor)) {
                    m_kAIPlanners.m_pCursor = pCursor;
                    m_kCriticalSection.Leave();
                    return true;
                }
            }
        }
        m_kAIPlanners.m_pCursor = pCursor;
        m_kCriticalSection.Leave();
    }
    return false;
}

bool ProcessManager::DetectAttack(MobileActor* pActor) {   // 0x00570c60
    if (pActor && pActor->IsActiveInline()) {
        float fRadius = g_pWorldController->GetFloatGameSetting(GMST_fAlarmRadius);
        m_kCriticalSection.Enter("ProcessManager::DetectAttack");
        IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
        for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = m_kAIPlanners.GetNext()) {
            AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
            if (!pPlanner) continue;
            MobileActor* pMobile = pPlanner->m_pMobileActor;
            if (pMobile && pMobile != pActor && pMobile->IsActiveInline() && !pActor->GetFriendlyActorList()->Contains(pMobile)) {
                if (!g_pDataHandler->m_pCurrentInteriorCell || pActor->GetCell() == pMobile->GetCell()) {
                    if (GetDistance(pActor->GetReferencePosition(), pMobile->GetReferencePosition()) <= fRadius && DetectByActor(pMobile, pActor)) {
                        m_kAIPlanners.m_pCursor = pCursor;
                        m_kCriticalSection.Leave();
                        return true;
                    }
                }
            }
        }
        m_kAIPlanners.m_pCursor = pCursor;
        m_kCriticalSection.Leave();
    }
    return false;
}

// The distance is measured to the middle of the body.
void ProcessManager::FindActorsInProximity(const NiPoint3* pPosition, float fRange, IteratedList* pResults) {   // 0x005702b0
    NiPoint3 kCenter;
    fRange *= fRange;
    m_kCriticalSection.Enter("ProcessManager::ProximityList");
    IteratedList::Node* pCursor = m_kAIPlanners.m_pCursor;
    for (IteratedList::Node* pNode = m_kAIPlanners.GetFirst(); pNode; pNode = m_kAIPlanners.GetNext()) {
        AIPlanner* pPlanner = (AIPlanner*)pNode->m_pData;
        if (!pPlanner || !pPlanner->m_pMobileActor || !pPlanner->m_pMobileActor->IsActiveInline()) continue;
        MobileActor* pMobile = pPlanner->m_pMobileActor;
        if (pMobile && !IsDead(pMobile) && pMobile->IsNotKnockedDownOrOut()) {
            kCenter = *pMobile->GetReferencePosition();
            kCenter.z += pMobile->m_fHeight * 0.5f;
            float fX = kCenter.x - pPosition->x;
            float fY = kCenter.y - pPosition->y;
            float fZ = kCenter.z - pPosition->z;
            float fDistance = fZ * fZ;
            fDistance += fX * fX;
            fDistance += fY * fY;
            if (fDistance < fRange) pResults->AddTail(pMobile);
        }
    }
    kCenter = *m_pMobilePlayer->GetReferencePosition();
    kCenter.z += m_pMobilePlayer->m_fHeight * 0.5f;
    float fX = kCenter.x - pPosition->x;
    float fY = kCenter.y - pPosition->y;
    float fZ = kCenter.z - pPosition->z;
    if (fX * fX + fY * fY + fZ * fZ < fRange) pResults->AddTail(m_pMobilePlayer);
    m_kAIPlanners.m_pCursor = pCursor;
    m_kCriticalSection.Leave();
}
