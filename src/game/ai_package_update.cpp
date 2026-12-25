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

// NOT MATCHING YET (0x005349b0): 12 bytes, eax, ecx and edx rotated from the
// read of the list on. Tried the path or its list in a local, other emptiness
// tests, getters, and helpers for more or less of the block.
static inline void TakeNextPoint(AIPackageTravel* pPackage) {
    pPackage->m_kTargetPosition = GetFirstPoint(pPackage->m_pPath->m_kPoints);
    pPackage->m_pPath->m_kPoints.pop_front();
    pPackage->m_pOwningActor->m_kActionData.m_kWalkDestination = pPackage->m_kTargetPosition;
    pPackage->m_bMoving = true;
}

static inline bool IsMoving(AIPackageTravel* pPackage) { return pPackage->m_bMoving; }

void AIPackageTravel::Update() {
    if (IsRunning() && !m_bDone) {
        if (!IsMoving(this) && m_pPath->m_kPoints.size()) TakeNextPoint(this);
        if (!m_bDone && IsMoving(this)) WalkToTarget();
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
