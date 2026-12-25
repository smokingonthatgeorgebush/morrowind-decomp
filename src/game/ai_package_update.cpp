// TES3::AIPackage: what each kind does every frame.
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/global_variable.h>
#include <game/iterated_list.h>
#include <game/mobile_active.h>
#include <game/reference.h>
#include <game/world_controller.h>

bool CanReachActor(MobileActor* pActor, MobileActor* pTarget, float fDistance);   // 0x0053b830
float __cdecl GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70

// A negative duration is already over; zero never runs out.
bool AIPackage::IsDurationOver() {
    m_bDone = false;
    if (!m_bStarted) return false;
    float fDuration = m_usDuration;
    if (fDuration < 0.0f) return m_bDone = true;
    float fHour = g_pWorldController->m_pGvarGameHour->GetFloatValue();
    if (fDuration != 0.0f) {
        if (fHour - m_fStartGameHour >= fDuration) return m_bDone = true;
        if ((float)(m_iHourOfDay * 0.01) == fHour) m_bDone = true;
    }
    return m_bDone;
}

void AIPackageWander::Update() {
    if (IsRunning() && !m_bDone) {
        if (IsDurationOver() && m_bDone) return;
        if (!m_bMoving) ChooseDestination();
        if (m_bMoving) WalkToTarget();
    }
}

void AIPackageEscort::Update() {
    if (IsRunning() && !m_bDone) {
        if (IsDurationOver() && m_bDone) return;
        if (!m_bMoving) ChooseDestination();
        if (!m_bDone && m_bMoving) WalkToTarget();
    }
}

// Remembers where the followed actor went, one point every time it got 128
// units farther than the distance to keep.
// NOT MATCHING YET (0x00536030): 6 bytes long. The original calls the copy
// constructor of the new list node (0x00653de0), ours inlines it. Tried
// push_back, insert at the end with and without a count, both in helpers, the
// distance through a getter and other orders of the branches.
void AIPackageFollow::Update() {
    if (IsRunning() && !m_bDone) {
        if (IsDurationOver() && m_bDone) return;
        if (!m_pTargetActor) {
            m_bDone = true;
        } else {
            WorldPoint kTarget;
            kTarget = *m_pTargetActor->GetReferencePosition();
            if (GetDistance(&m_kLastTargetPosition, &kTarget) > m_fDistance + 128.0f) {
                m_kLastTargetPosition = kTarget;
                m_kPoints.push_back(kTarget);
            }
        }
        ChooseDestination();
        if (!m_bDone) WalkToTarget();
    }
}

// NOT MATCHING YET (0x005349b0): the original calls list<NiPoint3>::erase
// (0x005365c0); ours inlines it. pop_front, erase(begin()) and
// inline_depth(1) all inline it.
void AIPackageTravel::Update() {
    if (IsRunning() && !m_bDone) {
        if (!m_bMoving && m_pPath->m_kPoints.size()) {
            m_kTargetPosition = m_pPath->m_kPoints.front();
            m_pPath->m_kPoints.pop_front();
            m_pOwningActor->m_kActionData.m_kWalkDestination = m_kTargetPosition;
            m_bMoving = true;
        }
        if (!m_bDone && m_bMoving) WalkToTarget();
    }
}

void AIPackageActivate::Update() {
    if (IsRunning() && !m_bDone) {
        if (GetDistance(m_pOwningActor->GetReferencePosition(), &m_kTargetPosition) > 128.0f) {
            m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_WALK;
        } else {
            m_pTargetReference->Activate(m_pOwningActor->m_pReference, 1);
        }
    }
}

bool AIPackageActivate::IsRunning() {
    if (m_bStarted || m_bDone) return true;
    m_bFinalized = false;
    if (m_pOwningActor && m_pOwningActor->IsActiveInline()) {
        m_pOwningActor->GetAnimationController()->StopTurning();
        if (m_pTargetReference) {
            Cell* pCell = m_pTargetReference->GetCell();
            MobileActor* pActor = m_pOwningActor;
            if (!pCell || pActor->GetCell() == pCell) {
                m_kTargetPosition = m_pTargetReference->m_kPosition;
                m_pOwningActor->m_kActionData.m_kWalkDestination = m_kTargetPosition;
                m_bStarted = true;
                return true;
            }
        }
        m_pOwningActor->StopMoving();
        m_pOwningActor->m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        m_bDone = true;
        m_bStarted = true;
        return true;
    }
    return false;
}

// Makes the two friends, and takes over the path kept from a save game. Each
// follower keeps 128 units further back than the one before it.
bool AIPackageFollow::IsRunning() {   // 0x005357f0
    if (m_bStarted || m_bDone) return true;
    m_bFinalized = false;
    if (!m_pOwningActor || !m_pOwningActor->IsActiveInline()) return false;
    if (!m_pTargetActor || !m_pTargetActor->IsActiveInline()) {
        m_bDone = true;
        return false;
    }
    if (!m_pOwningActor->GetFriendlyActorList()->Contains(m_pTargetActor)) m_pTargetActor->AddFriendlyActor(m_pOwningActor);
    bool bHasPath = false;
    std::list<WorldPoint>* pSavedPath = (std::list<WorldPoint>*)m_pOwningActor->m_pList3A0;
    if (pSavedPath) {
        m_kPoints = *pSavedPath;
        m_pOwningActor->SetList3A0(0);
        bHasPath = true;
    }
    m_fDistance = 0.0f;
    IteratedList* pFriends = m_pTargetActor->GetFriendlyActorList();
    unsigned short usCount = pFriends->GetCount();
    if (usCount > 2) {
        unsigned short i;
        for (i = 0; i < usCount; i++) {
            IteratedList::Node* pFriend = pFriends->GetAt(i);
            if (pFriend && pFriend->m_pData == m_pOwningActor) break;
        }
        m_fDistance = i * 128.0f;
    }
    if (!bHasPath && !CanReachActor(m_pOwningActor, m_pTargetActor, m_fDistance + 384.0f)) return m_bStarted;
    m_pOwningActor->GetAnimationController()->StopTurning();
    m_fStartGameHour = g_pWorldController->m_pGvarGameHour->GetFloatValue();
    m_pOwningActor->m_sGreetDuration = 0;
    m_kTargetPosition = *m_pTargetActor->GetReferencePosition();
    m_kLastTargetPosition = m_kTargetPosition;
    m_bMoving = true;
    m_bStarted = true;
    return true;
}
