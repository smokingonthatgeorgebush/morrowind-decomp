// ActorAnimationController::StartAttackAnimation.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/util.h>
#include <game/world_controller.h>

// Looks up the timings of the attack, by its type, in the animation for the
// readied weapon. A creature without the attack it chose uses its first one
// (group 0x83); without that either, there is no attack.
void ActorAnimationController::StartAttackAnimation(float fSwing) {   // 0x005411c0
    m_fAttackFollowTiming = -1.0f;
    m_fMinAttackTiming = 0.0f;
    m_fMaxAttackTiming = 0.0f;
    m_fMinHitTiming = 0.0f;
    m_fHitTiming = 0.0f;
    m_fAttachTiming = 0.0f;
    m_fStrikeWhenAttackSwingReaches = fSwing;
    m_ucAttackAnimGroup = m_pMobileActor->GetReadiedWeaponAnimationGroup();
    // Indices of the animation's text keys; -1 for one the attack has not got.
    int iStart, iMinAttack = -1, iMaxAttack = -1, iHit, iMinHit = -1;
    switch (m_pMobileActor->m_kActionData.m_ucPhysicalAttackType) {
    case 1:
        iStart = 6;
        iMinAttack = 7;
        iMaxAttack = 8;
        iHit = 10;
        iMinHit = 9;
        m_iPlaybackType = 5;
        break;
    case 2:
        iStart = 17;
        iMinAttack = 18;
        iMaxAttack = 19;
        iHit = 21;
        iMinHit = 20;
        m_iPlaybackType = 6;
        break;
    case 3:
        iStart = 28;
        iMinAttack = 29;
        iMaxAttack = 30;
        iHit = 32;
        iMinHit = 31;
        m_iPlaybackType = 7;
        break;
    case 4:
        iStart = 6;
        iMinAttack = 8;
        iMaxAttack = 9;
        iHit = 11;
        iMinHit = 10;
        m_iPlaybackType = 0;
        m_fAttachTiming = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, 7);
        if (m_fAttachTiming == 0.0f) m_fAttachTiming = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, 13);
        break;
    case 5:
    case 6:
    case 7:
        iStart = 0;
        iHit = 1;
        m_iPlaybackType = 0;
        if (!m_pAnimationData->HasAnimGroupLayer(m_ucAttackAnimGroup)) {
            if (m_ucAttackAnimGroup >= 0x86) {
                m_ucAttackAnimGroup -= 3;
                if (!m_pAnimationData->HasAnimGroupLayer(m_ucAttackAnimGroup)) m_ucAttackAnimGroup = 0xFF;
            } else {
                m_ucAttackAnimGroup = 0xFF;
            }
            if (m_ucAttackAnimGroup == 0xFF) {
                m_ucAttackAnimGroup = 0x83;
                if (!m_pAnimationData->HasAnimGroupLayer(0x83)) return;
            }
        }
        break;
    default:
        return;
    }
    m_pAnimationData->m_fWeaponSpeed = m_pMobileActor->GetWeaponSpeed();
    if (iMinAttack != -1) m_fMinAttackTiming = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, iMinAttack);
    if (iMaxAttack != -1) m_fMaxAttackTiming = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, iMaxAttack);
    if (iHit != -1) m_fHitTiming = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, iHit);
    if (iMinHit != -1) m_fMinHitTiming = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, iMinHit);
    m_fStartTime = m_pAnimationData->GetActionTiming(m_ucAttackAnimGroup, iStart);
    if (m_pMobileActor->m_cActorType == 1 && m_pMobileActor->m_kActionData.m_pTarget->m_cActorType != 0) {
        int iOdds = g_pWorldController->GetGameSettingValue(GMST_iVoiceAttackOdds);
        if (TES3_Rand(0) % 100 < iOdds) m_pMobileActor->PlayVoiceover(5);
    }
    m_pMobileActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_SWING_UP;
    m_pMobileActor->m_kActionData.m_fSwingTimer = 0.0f;
}
