// Pursuing another actor: one step towards the destination. Working names.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/mobile_active.h>

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return kFirst.x == kSecond.x && kFirst.y == kSecond.y && kFirst.z == kSecond.z;
}

void PursuitData::WalkToDestination() {   // 0x00576de0
    if (!IsSamePoint(m_pActor->m_kActionData.m_kWalkDestination, m_kDestination)) m_pActor->m_kActionData.m_kWalkDestination = m_kDestination;
    if (m_pActor->WalkTo(&m_kDestination)) {   // it can't
        if (!m_pActor->GetActorBit(9)) m_pActor->SetInstantVelocity(NiPoint3::ZERO);
        m_pActor->ClearMovementFlags();
        if (m_bHasPathGrid) {
            m_bNeedsPathGrid = true;
            return;
        }
    }
    if (!(m_pActor->m_fUnknownC4 > 0.0f)) {
        m_pActor->AdjustHeightTo(&m_kDestination);
        m_pActor->GetAnimationController()->FacePoint(&m_kDestination, false);
    }
    m_pActor->m_usMovementFlags |= 0x201;
}
