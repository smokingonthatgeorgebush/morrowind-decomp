// ActorAnimationController::CalculateMovementSpeed.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#define HIBYTE(w) ((unsigned char)(((unsigned short)(w) >> 8) & 0xFF))

static inline bool IsWalking(unsigned short usFlags) {
    return HIBYTE(usFlags) & 1;
}

static inline bool GetBit(unsigned int uiFlags, int iBit) {
    return (uiFlags >> iBit) & 1;
}

float ActorAnimationController::CalculateMovementSpeed() {
    float fSpeed = 0.0f;
    if (!m_pMobileActor) return 0.0f;
    Statistic* pEncumbrance = &m_pMobileActor->m_kEncumbrance;
    float fEncumbrance = pEncumbrance->GetCurrent();
    if (pEncumbrance->GetBase() < fEncumbrance) return 0.0f;
    unsigned int uiMovement = m_pMobileActor->m_usMovementFlags;
    if (GetBit(uiMovement, 13)) {
        fSpeed = m_pMobileActor->CalculateFlySpeed();
    } else if (GetBit(uiMovement, 11)) {
        if (GetBit(uiMovement, 9)) fSpeed = m_pMobileActor->CalculateSwimRunSpeed();
        else fSpeed = m_pMobileActor->CalculateSwimSpeed();
    } else if (GetBit(uiMovement, 9)) {
        fSpeed = m_pMobileActor->CalculateRunSpeed();
    } else if (IsWalking((unsigned short)uiMovement)) {
        fSpeed = m_pMobileActor->CalculateWalkSpeed();
    }
    return fSpeed;
}
