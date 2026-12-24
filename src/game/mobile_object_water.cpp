// MobileObject::WaterImpact: landing in water, and leaving it.
#include <game/audio_controller.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/world_controller.h>

static inline void PlayWaterLanding(Reference* pReference) {
    AudioController* pAudio = g_pWorldController->m_pAudioController;
    g_pDataHandler->AddSound(g_pWorldController->m_pSoundDefaultLandWater, pReference, 0,
        pAudio->m_ucVolumeFootsteps * pAudio->m_ucVolumeMaster / 250, 1.0f, false, 0);
}

// The movement bits: 11 swimming, 12 jumping, 14 falling, 15 sliding.
void MobileObject::WaterImpact(bool bEntered) {
    if (bEntered) {
        m_usMovementFlags |= 0x800;
        ClearUseAirPhysicsFlag();
        SetConstantVelocity(NiPoint3::ZERO);
        if (GetMovementBit(14)) {
            JumpingFalling(false);
            PlayWaterLanding(m_pReference);
        }
        if (GetMovementBit(12)) {
            SetJumping(false);
            PlayWaterLanding(m_pReference);
        }
        if (GetMovementBit(15)) SetSlopeSliding(false);
    } else {
        m_usMovementFlags &= ~0x800;
    }
}
