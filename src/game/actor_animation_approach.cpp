// ActorAnimationController::TurnToward.
#include <math.h>
#include <game/actor_animation_controller.h>
#include <game/ai_position.h>
#include <game/mobile.h>
#include <game/world_controller.h>

// Whether the actor gets there with its next step (64 units at least). Unless
// bExact is set, a walking actor slows down between 512 and 64 units away, and
// a creature has arrived when half its length has.
// NOT MATCHING YET (0x0053ed30): 8 bytes; in the distance the original
// subtracts the second x before it loads bExact, ours after. Tried either axis
// first, the differences and their absolute values in locals, and helpers.
bool ActorAnimationController::TurnToward(NiPoint3* pFrom, NiPoint3* pTo, bool bExact) {
    float fRootSpeed = m_pAnimationData->m_fMovementSpeed;
    float fStep = g_pWorldController->m_fDeltaTime;
    fStep = CalculateMovementSpeed() * fStep * fRootSpeed;
    if (fStep < 64.0f) fStep = 64.0f;
    float fDistance = (float)fabs(pFrom->y - pTo->y) + (float)fabs(pFrom->x - pTo->x);
    if (!bExact) {
        if (!m_pMobileActor->GetMovementBit(9)) {
            if (m_fSpeedMultiplier < 1.0f) m_fSpeedMultiplier = 1.0f;
            float fFactor = 1.0f;
            if (m_fSpeedMultiplier > 2.0f) fFactor = 0.5f;
            if (fDistance > 64.0f && fDistance < 512.0f) {
                m_fSpeedMultiplier = (fDistance * 0.015625f + 2.0f) * fFactor * 0.1f;
                if (m_fSpeedMultiplier > 1.0f) m_fSpeedMultiplier = 1.0f;
                if (m_fSpeedMultiplier < 0.7f) m_fSpeedMultiplier = 0.7f;
            }
        }
        if (m_pMobileActor->m_cActorType == 0) {
            fDistance = fDistance - GetModelDepth(m_pMobileActor) * 0.5f;
            if (fDistance < 0.0f) fDistance = 0.0f;
        }
    }
    if (fDistance <= fStep) return true;
    return false;
}
