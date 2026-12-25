// MobileActor: turning on the spot and setting off to a point.
#include <float.h>
#include <math.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/mobile.h>
#include <game/path_search.h>
#include <game/reference.h>
#include <game/vector3.h>

#define RAD_TO_DEG 57.295776f
#define ABS(f) ((float)fabs(f))

// Turns by up to 15 degrees towards a facing in radians, the shorter way round.
// True once it needs no more turning.
bool MobileActor::TurnToFacing(float fFacing) {   // 0x0052f540
    bool bDone = true;
    if (IsDyingOrDeadAnim() || !IsNotKnockedDownOrOut()) return true;
    fFacing *= RAD_TO_DEG;
    float fTurn = fFacing - GetFacing() * RAD_TO_DEG;
    float fOtherWay;
    if (fTurn < 0.0f) fOtherWay = fTurn + 360.0f;
    else fOtherWay = -(360.0f - fTurn);
    float fDegrees = ABS(fTurn) > ABS(fOtherWay) ? fOtherWay : fTurn;
    if (ABS(fDegrees) > 1.0f) {
        if (fDegrees > 15.0f) {
            m_usMovementFlags |= 0x20;   // turning right
            MobileActor::SetFacing(GetFacingOffsetByDegrees(15.0f));
            bDone = false;
        } else if (fDegrees < -15.0f) {
            m_usMovementFlags |= 0x10;   // turning left
            MobileActor::SetFacing(GetFacingOffsetByDegrees(-15.0f));
            bDone = false;
        } else {
            MobileActor::SetFacing(GetFacingOffsetByDegrees(fDegrees));
            m_usMovementFlags &= ~0x30;
        }
    } else {
        m_usMovementFlags &= ~0x30;
    }
    return bDone;
}

// Remembers where the actor is and what it does, unless it is dying or already
// busy with something that has to be remembered.
static inline void SaveStateToResume(MobileActor* pActor) {
    if (!pActor->m_cReturnStage && !pActor->IsDyingOrDeadAnim()) {
        int iState = pActor->m_kActionData.m_cAIBehaviorState;
        if (iState != AI_BEHAVIOR_PURSUE && iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED
            && iState != AI_BEHAVIOR_FLEE && iState != AI_BEHAVIOR_FORCED_CAST) {
            pActor->m_kActionData.SetPositionBeforeCombat(pActor->m_pReference->m_kPosition);
            pActor->m_kActionData.SetFacingBeforeCombat((short)(pActor->GetFacing() * 5119.0f));
            pActor->m_kActionBeforeCombat = pActor->m_kActionData;
        }
    }
}

// Plans a way to a point over the cell's path grid and sets off. A point in
// another exterior cell is reached through the path point closest to it, and
// then one more. When there is no way, the actor resumes what it did before.
// Must not come first in this file: VC6 then gives it several exits instead of
// one (docs/vc6-idioms.md).
void MobileActor::StartPathTo(Vector3 kPoint) {   // 0x00530040
    if (m_pPursuit) StopPursuit();
    else SaveStateToResume(this);
    Cell* pCell = GetCell();
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pGrid && pGrid->m_usNodeCount) {
        if (m_pPath) m_pPath->EraseLists();
        else m_pPath = new AIPath;
        m_pPath->SetActor(this);
        m_pPath->SetTarget(0);
        m_pPath->Start(pGrid, pCell);
        Vector3 kFrom;
        kFrom = *GetReferencePosition();
        bool bSameCell = true;
        Cell* pFromCell = GetCell();
        Cell* pToCell = 0;
        if (!pFromCell->IsInterior()) {
            pToCell = GetExteriorCellAt((NiPoint3*)&kPoint);
            if (!pToCell->IsInterior() && pFromCell != pToCell) {
                bSameCell = false;
                kPoint = FindClosestPathPoint(this, (NiPoint3*)&kPoint);
            }
        }
        if (!m_pPath->FindPath((int)kFrom.x, (int)kFrom.y, (int)kFrom.z, (int)kPoint.x, (int)kPoint.y, (int)kPoint.z)) {
            StopFleeing(PATH_FAILURE_NO_WAY);
            return;
        }
        if (!m_pPath->m_kPoints.size()) {
            StopFleeing(PATH_FAILURE_EMPTY);
            return;
        }
        if (!bSameCell) {
            WorldPoint kNext;
            kNext = NiPoint3::ZERO;
            kNext.x = FLT_MAX;
            kNext = *(const NiPoint3*)&FindPathPointInCell(pFromCell, pToCell, (NiPoint3*)&kPoint);
            if (kNext.x != FLT_MAX) m_pPath->AddPoint(kNext);
        }
        m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_FLEE);
    } else {
        StopFleeing(PATH_FAILURE_NO_GRID);
    }
}

// Taking part in the simulation, and its reference not disabled.
static inline bool IsInPlay(MobileActor* pActor) {
    if (pActor->GetActorBit(2) && pActor->m_pReference && pActor->m_pReference->GetDisabled()) return false;
    return pActor->GetActorBit(2);
}

static inline int GetEffect(MobileActor* pActor, int iAttribute) {
    return pActor->m_aiEffectAttributes[iAttribute];
}

static inline void AddPoint(AIPath* pPath, const WorldPoint& kPoint) {
    pPath->AddPoint(kPoint);
}

// The same for the way to another actor, unless that one is out of play, dying,
// or cannot be seen. If the target's cell has no path point close enough, the
// path ends at m_kTurnTarget; if it has one, that is added twice.
// NOT MATCHING YET (0x0052fc50): the original calls the list's insert for the
// last AddPoint, where ours inlines it. It matches once one more inlined call
// follows (a wrapper around the last StopFleeing does it), so the real
// source has one there that is not known. Getters for the pursuit, the path
// and the effects, one helper for all four StopFleeing calls, and a setter
// for the behaviour state were tried.
void MobileActor::StartPathToActor(MobileActor* pTarget) {   // 0x0052fc50
    if (m_pPursuit) StopPursuit();
    else SaveStateToResume(this);
    if (!pTarget || !IsInPlay(pTarget) || pTarget->IsDyingOrDeadAnim() ||
        pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY] || GetEffect(pTarget, EFFECT_ATTRIBUTE_CHAMELEON) >= 75) {
        StopFleeing(PATH_FAILURE_NO_TARGET);
        return;
    }
    Cell* pCell = GetCell();
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pGrid && pGrid->m_usNodeCount) {
        if (m_pPath) m_pPath->EraseLists();
        else m_pPath = new AIPath;
        m_pPath->SetActor(this);
        m_pPath->SetTarget(pTarget);
        m_pPath->Start(pGrid, pCell);
        Vector3 kFrom;
        kFrom = *GetReferencePosition();
        NiPoint3 kPoint = *pTarget->GetReferencePosition();
        Cell* pToCell = pTarget->GetCell();
        bool bSameCell = true;
        if (!pCell->IsInterior() && !pToCell->IsInterior() && pCell != pToCell) {
            bSameCell = false;
            kPoint = *(const NiPoint3*)&FindClosestPathPoint(this, &kPoint);
        }
        if (!m_pPath->FindPath((int)kFrom.x, (int)kFrom.y, (int)kFrom.z, (int)kPoint.x, (int)kPoint.y, (int)kPoint.z)) {
            StopFleeing(PATH_FAILURE_NO_WAY);
            return;
        }
        if (!m_pPath->m_kPoints.size()) {
            StopFleeing(PATH_FAILURE_EMPTY);
            return;
        }
        if (!bSameCell) {
            WorldPoint kNext;
            kNext = NiPoint3::ZERO;
            kNext.x = FLT_MAX;
            kNext = *(const NiPoint3*)&FindPathPointInCell(pCell, pToCell, &kPoint);
            if (kNext.x != FLT_MAX) m_pPath->AddPoint(kNext);
            else kNext = m_kTurnTarget;
            AddPoint(m_pPath, kNext);
        }
        m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_FLEE);
    } else {
        StopFleeing(PATH_FAILURE_NO_GRID);
    }
}
