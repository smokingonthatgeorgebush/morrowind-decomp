// MobileActor: moving up and down in water and in the air.
#include <math.h>
#include <game/mobile_actor_inline.h>

// Whether less than half the breath is left to an actor that can hold it.
static inline bool NeedsAir(MobileActor* pActor) {
    if (pActor->GetFlagBit25() && !pActor->IsDyingOrDeadAnim() && pActor->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] <= 0) {
        float fHalf = g_pWorldController->GetFloatGameSetting(GMST_fHoldBreathTime) * 0.5f;
        float fLeft = pActor->m_fHoldBreathTime;
        if (fLeft < fHalf) return true;
    }
    return false;
}

static inline void SwimUp(MobileActor* pActor) {
    pActor->m_kActionData.m_ucAnimStateAttack = 0x11;
    NiPoint3 kVelocity;
    kVelocity.x = NiPoint3::ZERO.x;
    kVelocity.y = NiPoint3::ZERO.y;
    kVelocity.z = 50.0f;
    pActor->UpdateInstantVelocity(kVelocity);
}

bool MobileActor::AdjustHeightTo(const NiPoint3* pPoint) {   // 0x00526bb0
    if (IsDyingOrDeadAnim()) return true;
    if (GetMovementBit(11) && IsUnderwater(64.0f) && NeedsAir(this)) {
        SwimUp(this);
        return false;
    }
    float fHeight = m_pReference->m_kPosition.z;
    float fChange = (float)fabs(fHeight - pPoint->z);
    if (fChange > 10.0f) {
        if (fHeight > pPoint->z) fChange = -fChange;
        float fNewHeight = fHeight + fChange;
        NiPoint3 kPoint;
        kPoint.x = pPoint->x;
        kPoint.y = pPoint->y;
        kPoint.z = fNewHeight;
        if ((GetMovementBit(11) && CanSwimAtPoint(this, &kPoint)) || (GetMovementBit(13) && CanFlyAt(&kPoint))) {
            m_kActionData.m_kWalkDestination.z = fNewHeight;
            NiPoint3 kVelocity;
            kVelocity.x = NiPoint3::ZERO.x;
            kVelocity.y = NiPoint3::ZERO.y;
            kVelocity.z = fChange;
            UpdateInstantVelocity(kVelocity);
            return false;
        }
    }
    return true;
}

bool MobileActor::SurfaceForAir() {   // 0x00527410
    if (GetMovementBit(11) && (FindCell(this)->m_uiCellFlags & 2)) {
        float fWaterLevel = GetCurrentWaterLevel();
        float fHead = m_pReference->m_kPosition.z;
        if (fHead < fWaterLevel) {
            fHead += g_pWorldController->GetFloatGameSetting(GMST_fSwimHeightScale) * (m_usHeightRescaled * 0.03125f);
            float fLimit = (!IsPureSwimmer() && GetBasePositionIsUnderwater()) ? fWaterLevel + 64.0f : fWaterLevel;
            if (fHead < fLimit && NeedsAir(this)) {
                SwimUp(this);
                return true;
            }
        }
    }
    return false;
}
