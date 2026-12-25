// Pursuing another actor: choosing where to walk. Working names.
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/cell.h>
#include <game/combat_session.h>
#include <game/mobile.h>
#include <game/mobile_active.h>

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return kFirst.x == kSecond.x && kFirst.y == kSecond.y && kFirst.z == kSecond.z;
}

PursuitData::PursuitData(MobileActor* pActor, MobileActor* pQuarry, bool bMayUsePathGrid, float fSightRange) {   // 0x00576650
    m_kDestination = NiPoint3::ZERO;
    m_pActor = pActor;
    m_pQuarry = pQuarry;
    SetHasDestination(false);
    SetFinished(false);
    SetNeedsPathGrid(false);
    SetHasPathGrid(false);
    m_bMayUsePathGrid = bMayUsePathGrid;
    m_kPath.clear();
    m_fSightRange = fSightRange;
    if (m_bMayUsePathGrid) {
        PathGrid* pGrid = pActor->GetCell()->GetPathGrid();
        if (pGrid && pGrid->m_usNodeCount) SetHasPathGrid(true);
    }
    NiPoint3 kTo = *m_pQuarry->GetReferencePosition();
    NiPoint3 kFrom = *m_pActor->GetReferencePosition();
    m_pActor->GetAnimationController()->StopTurning();
    m_pActor->m_fUnknownC4 = 0.0f;
    if (GetDistanceToActorBounds(m_pActor, m_pQuarry, true) < m_fSightRange) {
        float fHeight = m_pActor->m_fHeight;
        if (CanSee(&kFrom, fHeight, &kTo, kTo.z)) SetHasDestination(true);
    } else {
        if (!IsSamePoint(m_pActor->m_kTurnTarget, NiPoint3::ZERO)) {
            kTo = m_pActor->m_kTurnTarget;
            if (GetPointDistance(&kFrom, &kTo) < m_fSightRange) {
                float fHeight = m_pActor->m_fHeight;
                if (CanSee(&kFrom, fHeight, &kTo, kTo.z)) SetHasDestination(true);
            }
        }
        if (!HasPathGrid()) {
            kTo = *m_pQuarry->GetReferencePosition();
            SetHasDestination(true);
        }
    }
    if (HasDestination()) {
        m_kQuarryPosition = kTo;
        m_pActor->m_kTurnTarget = kTo;
        m_kDestination = kTo;
        if (m_pActor->GetMovementBit(13)) m_kDestination.z = m_pActor->GetReferencePosition()->z;
        m_pActor->m_kActionData.m_kWalkDestination = m_kDestination;
    } else if (HasPathGrid()) {
        SetNeedsPathGrid(true);
    } else {
        SetFinished(true);
    }
}

static inline void TakeNextPoint(PursuitData* pPursuit) {
    pPursuit->m_kDestination = GetFirstPoint(pPursuit->m_kPath);
    pPursuit->m_kPath.pop_front();
    pPursuit->m_pActor->m_kActionData.m_kWalkDestination = pPursuit->m_kDestination;
    pPursuit->m_bHasDestination = true;
}

void PursuitData::Update() {   // 0x00576be0
    if (NeedsPathGrid() && HasPathGrid()) return;
    if (IsFinished()) {
        m_kPath.clear();
        m_pActor = 0;
        m_pQuarry = 0;
        SetHasDestination(false);
        return;
    }
    if (!m_pActor || !m_pQuarry || !m_pActor->IsValidCombatTarget(m_pQuarry, true) || CanReachActor(m_pActor, m_pQuarry, 0.0f)) {
        SetFinished(true);
        return;
    }
    NiPoint3 kTo;
    // Flying and swimming actors that face their quarry only change height.
    if (m_pActor->GetMovementBit(13) || m_pActor->GetMovementBit(11)) {
        kTo = *m_pQuarry->GetReferencePosition();
        if (m_pActor->GetAnimationController()->TurnToward(m_pActor->GetReferencePosition(), &kTo, true)) {
            if (m_pActor->AdjustHeightTo(&kTo)) SetFinished(true);
            return;
        }
    }
    kTo = *m_pQuarry->GetReferencePosition();
    if (GetPointDistance(&m_kQuarryPosition, &kTo) > 128.0f) {
        m_kQuarryPosition = kTo;
        m_kPath.push_back(kTo);
    } else if (!m_kPath.size()) {
        m_kPath.push_back(kTo);
    }
    if (!HasDestination() && m_kPath.size()) TakeNextPoint(this);
    if (HasDestination()) WalkToDestination();
    if (m_pActor->GetAnimationController()->TurnToward(m_pActor->GetReferencePosition(), &m_kDestination, true)) SetHasDestination(false);
}
