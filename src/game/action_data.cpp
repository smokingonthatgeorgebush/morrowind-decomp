// ActionData: its start values, target setters and packed directions.
#include <game/mobile.h>
#include <ni/NiPoint3.h>
#include <float.h>

// NOT MATCHING YET (0x0052e7a0): 6 bytes, the order of the first two
// instructions. Tried: other positions for the state assignment, a member
// initialiser and an inline setter.
ActionData::ActionData() {
    m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    m_ucAnimStateAttack = ATTACK_STATE_IDLE;
    m_ucBlockingState = 0;
    m_ucPhysicalAttackType = 0;
    m_ucAnimSectionCurrentAction = 0;
    m_usLastBarterHoursPassed = 0;
    m_sFightAttrCombatChange = 0;
    m_sDispositionCombatChange = 0;
    m_fLastWitnessedCrimeTimestamp = 0.0f;
    m_sRescaledFacingBeforeCombat = 0;
    m_ucAnimGroupStunEffect = 0xFF;
    m_ucAnimGroupBlocking = 0xFF;
    m_ucAnimGroupCurrentAction = 0xFF;
    m_kLastPositionBeforeCombat = NiPoint3::ZERO;
    m_kWalkDestination = NiPoint3::ZERO;
    m_pTarget = 0;
    m_pHitTarget = 0;
    m_pStolenFromFactionOrNPC = 0;
    m_pNockedProjectile = 0;
    m_fAttackSwing = 0.0f;
    m_fSwingTimer = 0.0f;
    m_fPhysicalDamage = 0.0f;
    m_sCountAIPackages = -1;
    m_asQuantizedHitAngle[0] = g_asZeroDirection[0];
    m_asQuantizedHitAngle[1] = g_asZeroDirection[1];
    m_asQuantizedHitAngle[2] = g_asZeroDirection[2];
    m_bAttackWasBlocked = false;
    m_kHomePosition.x = FLT_MAX;
    m_kHomePosition.y = 0.0f;
    m_kHomePosition.z = 0.0f;
    m_kUnknown48 = NiPoint3::ZERO;
}

void ActionData::SetTarget(MobileActor* pActor, int iUnused) {
    if (pActor) m_pTarget = pActor;
    else m_pTarget = 0;
}

void ActionData::SetHitTarget(MobileActor* pActor, int iUnused) {
    if (pActor) m_pHitTarget = pActor;
    else m_pHitTarget = 0;
}

// NOT MATCHING YET (0x00532170): the original keeps x and y on the FPU stack
// while it stores z (86 bytes, ours 102). Tried: float locals, the NiPoint3
// constructor, inline helpers, division, a double scale and z first.
NiPoint3 UnpackDirection(QuantizedDirection kPacked) {
    NiPoint3 kResult;
    kResult.x = kPacked.x * (1.0f / 16384.0f);
    kResult.y = kPacked.y * (1.0f / 16384.0f);
    kResult.z = kPacked.z * (1.0f / 16384.0f);
    return kResult;
}
