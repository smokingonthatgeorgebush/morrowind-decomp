// TES3::MobileActor: a helpless body rising to the surface.
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

static inline bool IsNearZero(float f) { return f > 0.0f ? f < 0.001f : -f < 0.001f; }
static inline bool IsDead(const ActionData& kData) { return kData.m_ucAnimStateAttack == ATTACK_STATE_DEAD; }

// Moves up until something is in the way. A dead actor then leaves the
// simulation; any other can act again.
void MobileActor::UpdateCorpseFloatingUp() {   // 0x0052e8b0
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD && !GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
    SetConstantVelocity(NiPoint3::ZERO);
    NiPoint3 kUp;
    kUp = NiPoint3::ZERO;
    kUp.z = 25.0f;
    UpdateInstantVelocity(kUp);
    bool bWaited = true;
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD && m_sGreetDuration > 0) {
        m_sGreetDuration = 0;
        bWaited = false;
    }
    if (m_sGreetDuration == 0 && IsNearZero(m_fThisFrameDistanceMoved) && m_pReference) {
        if (IsDead(m_kActionData)) {
            if (bWaited) {
                g_pWorldController->m_pMobManager->RemoveMob(m_pReference);
                ResetCollisionGroup();
                m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
            }
        } else {
            if (m_cActorType == 2) m_uiActorFlags &= ~MOBILE_FLAG_COMMANDED;
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
        }
    }
}
