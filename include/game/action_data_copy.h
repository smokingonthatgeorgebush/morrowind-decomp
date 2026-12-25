// ActionData::operator=, for the callers that inline it: a compiler-made
// copy operator in the original, which mobile_actor.cpp has out of line.
#ifndef GAME_ACTION_DATA_COPY_H
#define GAME_ACTION_DATA_COPY_H

#include <game/mobile.h>

// Memberwise, skipping the padding.
inline ActionData& ActionData::operator=(const ActionData& kOther) {   // 0x0052f690
    m_sFightAttrCombatChange = kOther.m_sFightAttrCombatChange;
    m_sDispositionCombatChange = kOther.m_sDispositionCombatChange;
    m_fAttackSwing = kOther.m_fAttackSwing;
    m_fSwingTimer = kOther.m_fSwingTimer;
    m_fPhysicalDamage = kOther.m_fPhysicalDamage;
    m_cAIBehaviorState = kOther.m_cAIBehaviorState;
    m_ucAnimStateAttack = kOther.m_ucAnimStateAttack;
    m_ucBlockingState = kOther.m_ucBlockingState;
    m_ucAnimGroupStunEffect = kOther.m_ucAnimGroupStunEffect;
    m_ucPhysicalAttackType = kOther.m_ucPhysicalAttackType;
    m_ucAnimSectionCurrentAction = kOther.m_ucAnimSectionCurrentAction;
    m_ucAnimGroupCurrentAction = kOther.m_ucAnimGroupCurrentAction;
    m_ucAnimGroupBlocking = kOther.m_ucAnimGroupBlocking;
    m_asQuantizedHitAngle[0] = kOther.m_asQuantizedHitAngle[0];
    m_asQuantizedHitAngle[1] = kOther.m_asQuantizedHitAngle[1];
    m_asQuantizedHitAngle[2] = kOther.m_asQuantizedHitAngle[2];
    m_sRescaledFacingBeforeCombat = kOther.m_sRescaledFacingBeforeCombat;
    m_pTarget = kOther.m_pTarget;
    m_pHitTarget = kOther.m_pHitTarget;
    m_usLastBarterHoursPassed = kOther.m_usLastBarterHoursPassed;
    m_pStolenFromFactionOrNPC = kOther.m_pStolenFromFactionOrNPC;
    m_bAttackWasBlocked = kOther.m_bAttackWasBlocked;
    m_pNockedProjectile = kOther.m_pNockedProjectile;
    m_sCountAIPackages = kOther.m_sCountAIPackages;
    m_kHomePosition = kOther.m_kHomePosition;
    m_kUnknown48 = kOther.m_kUnknown48;
    m_kLastPositionBeforeCombat = kOther.m_kLastPositionBeforeCombat;
    m_kWalkDestination = kOther.m_kWalkDestination;
    m_fLastWitnessedCrimeTimestamp = kOther.m_fLastWitnessedCrimeTimestamp;
    return *this;
}

#endif // GAME_ACTION_DATA_COPY_H
