// AIPath: the area a path is searched in, and walking along the path.
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/cell.h>
#include <game/mobile.h>
#include <game/path_search.h>
#include <game/reference.h>

// NiBound: a sphere.
struct Bound {
    Bound();                                       // 0x006f25e0: at the origin, without a size
    ~Bound();                                      // 0x006e9a00: empty
    void Set(const Bound& kOther);                 // 0x006ed100

    NiPoint3 m_kCenter;                            // +0x00
    float m_fRadius;                               // +0x0C
};

// An exterior cell is 8192 units wide. For an interior the area is what its
// references cover, and always takes in the origin.
void AIPath::SetBounds(Cell* pCell) {   // 0x00544c70
    if (!pCell) return;
    if (!pCell->IsInterior()) {
        m_iOriginX = pCell->GetExteriorGridX() << 13;
        m_iOriginY = pCell->GetExteriorGridY() << 13;
        m_iExtentX = m_iOriginX + 8192;
        m_iExtentY = m_iOriginY + 8192;
        m_bInterior = false;
        return;
    }
    m_bInterior = true;
    NiPoint3 kMin;
    NiPoint3 kMax;
    kMin = NiPoint3::ZERO;
    kMax = NiPoint3::ZERO;
    Bound kBound;
    ReferenceList* pReferences = 0;
    for (int i = 0; i < 2; i++) {
        switch (i) {
        case 0:
            pReferences = &pCell->m_kPersistentRefs;
            break;
        case 1:
            pReferences = pCell->GetTemporaryRefs();
            break;
        }
        if (!pReferences) continue;
        for (Reference* pReference = pReferences->GetHead(); pReference; pReference = pReferences->GetNext(pReference)) {
            if (pReference->GetDeleted()) continue;
            kBound.Set(*(const Bound*)pReference->GetSceneGraphNode()->GetWorldBound());
            float fEdge = kBound.m_kCenter.x + kBound.m_fRadius;
            if (fEdge > kMax.x) kMax.x = fEdge;
            fEdge = kBound.m_kCenter.y + kBound.m_fRadius;
            if (fEdge > kMax.y) kMax.y = fEdge;
            fEdge = kBound.m_kCenter.x - kBound.m_fRadius;
            if (fEdge < kMin.x) kMin.x = fEdge;
            fEdge = kBound.m_kCenter.y - kBound.m_fRadius;
            if (fEdge < kMin.y) kMin.y = fEdge;
        }
    }
    m_iOriginX = (int)kMin.x;
    m_iOriginY = (int)kMin.y;
    m_iExtentX = (int)kMax.x - m_iOriginX;
    m_iExtentY = (int)kMax.y - m_iOriginY;
}

// Whether an actor can get within fDistance of another one directly.
bool CanReachActor(MobileActor* pActor, MobileActor* pTarget, float fDistance);   // 0x0053b830

// Bits of MobileObject::m_usMovementFlags.
enum { MOVE_FORWARD = 0x1, MOVE_WALKING = 0x100, MOVE_RUNNING = 0x200 };

static inline void SetMovement(MobileActor* pActor, int iFlags) {
    pActor->m_usMovementFlags |= iFlags;
}

// An actor in the air (flag 9) keeps its speed.
static inline void StopActor(MobileActor* pActor) {
    if (!pActor->GetActorBit(9)) pActor->SetInstantVelocity(NiPoint3::ZERO);
}

// Turns and moves the actor towards the point. The path ends when the target
// can be reached directly, when the actor cannot get on, and at the last point
// of a path to a place. In combat, or after a target, the actor runs. It does
// not move while m_fUnknownC4 is above zero.
void AIPath::WalkToNextPoint(NiPoint3* pPoint) {   // 0x005464e0
    if (!(m_pActor->m_kActionData.m_kWalkDestination.x == pPoint->x &&
          m_pActor->m_kActionData.m_kWalkDestination.y == pPoint->y &&
          m_pActor->m_kActionData.m_kWalkDestination.z == pPoint->z)) {
        m_pActor->m_kActionData.m_kWalkDestination = *pPoint;
    }
    if (m_pTarget && CanReachActor(m_pActor, m_pTarget, 0.0f)) {
        m_bHasNextPoint = false;
        m_kPoints.clear();
        m_bFinished = true;
        return;
    }
    bool bMorePoints = true;
    if (!m_kPoints.size()) bMorePoints = false;
    if (m_bHasNextPoint) {
        if (m_pActor->WalkTo(pPoint)) {
            m_bHasNextPoint = false;
            m_kPoints.clear();
            m_bFinished = true;
            return;
        }
        if (m_pActor->m_fUnknownC4 <= 0.0f && (m_pTarget || m_pActor->GetFlagInCombat())) {
            m_pActor->m_usMovementFlags |= MOVE_RUNNING | MOVE_FORWARD;
        } else {
            m_pActor->m_usMovementFlags &= ~MOVE_RUNNING;
            SetMovement(m_pActor, MOVE_WALKING | MOVE_FORWARD);
        }
        if (m_pActor->GetFlagInCombat() && m_bInterior && m_pActor->m_fUnknownC4 <= 0.2f) StopActor(m_pActor);
        if (m_pActor->m_fUnknownC4 <= 0.0f) m_pActor->GetAnimationController()->FacePoint(pPoint, false);
    }
    if (m_pActor->GetAnimationController()->TurnToward(m_pActor->GetReferencePosition(), pPoint, bMorePoints)) {
        m_bHasNextPoint = false;
        if (m_pActor->GetFlagInCombat() && m_bInterior) {
            StopActor(m_pActor);
            m_pActor->ClearMovementFlags();
        }
        if (!bMorePoints && !m_pTarget) {
            m_kPoints.clear();
            m_pActor->ClearMovementFlags();
            m_bFinished = true;
        }
    }
}

// NOT MATCHING YET (0x00546370): 4 bytes differ. Where pop_front makes its
// iterator, the original loads the first node into edx and the iterator's
// address into eax; ours has the two the other way round. pop_front by helper
// or reference, erase(begin()), and all mixes of getters for the flags were
// tried.
void AIPath::Follow() {
    if (!m_bStarted) {
        if (!m_bFinished) {
            m_pActor->GetAnimationController()->StopTurning();
            m_kNextPoint = NiPoint3::ZERO;
            SetHasNextPoint(false);
            m_bStarted = true;
        }
    }
    if (m_bFinished) {
        m_pActor->StopFleeing(PATH_FAILURE_NONE);
        return;
    }
    if (!m_bHasNextPoint) {
        if (m_kPoints.size()) {
            m_kNextPoint = GetFirstPoint(m_kPoints);
            m_kPoints.pop_front();
            if (m_pActor->GetMovementBit(13)) m_kNextPoint.z = m_pActor->GetReferencePosition()->z;
            m_pActor->m_kActionData.m_kWalkDestination = m_kNextPoint;
            SetHasNextPoint(true);
        } else {
            m_bFinished = true;
        }
    }
    if (m_bHasNextPoint) WalkToNextPoint(&m_kNextPoint);
}
