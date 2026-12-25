// MobileActor::StartPathTo.
#include <float.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/mobile.h>
#include <game/path_search.h>
#include <game/reference.h>
#include <game/vector3.h>

// Remembers where the actor is and what it does, unless it is dying or already
// busy with something that has to be remembered.
static inline void SaveStateToResume(MobileActor* pActor) {
    if (!pActor->m_cUnknownC0 && !pActor->IsDyingOrDeadAnim()) {
        int iState = pActor->m_kActionData.m_cAIBehaviorState;
        if (iState != AI_BEHAVIOR_5 && iState != AI_BEHAVIOR_ATTACK && iState != AI_BEHAVIOR_ALARMED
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
// NOT MATCHING YET (0x00530040): 857 bytes against 838. All of it matches but the
// exit: the original jumps to the one epilogue after setting the state, VC6
// copies ours there. Tried: else chains, early returns, gotos, a do loop, the
// reason in a variable, and an inline helper for the failures.
void MobileActor::StartPathTo(Vector3 kPoint) {   // 0x00530040
    if (m_pPursuit) ResumeCombat();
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
            ResumeAfterCast(3);
            return;
        }
        if (!m_pPath->m_kPoints.size()) {
            ResumeAfterCast(4);
            return;
        }
        if (!bSameCell) {
            NiPoint3 kNext;
            kNext = NiPoint3::ZERO;
            kNext.x = FLT_MAX;
            kNext = *(const NiPoint3*)&FindPathPointInCell(pFromCell, pToCell, (NiPoint3*)&kPoint);
            if (kNext.x != FLT_MAX) m_pPath->AddPoint(kNext);
        }
        m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_FLEE);
    } else {
        ResumeAfterCast(2);
    }
}
