// ActorAnimationController: starting the spellcasting animation.
#include <game/actor_animation_controller.h>
#include <game/animation_data.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/util.h>
#include <game/world_controller.h>

void ActorAnimationController::StartCastAnimation() {
    m_fAttackFollowTiming = -1.0f;
    m_fMinAttackTiming = 0.0f;
    m_fMaxAttackTiming = 0.0f;
    m_fMinHitTiming = 0.0f;
    m_fHitTiming = 0.0f;
    m_fStrikeWhenAttackSwingReaches = 0.0f;
    m_cAnimGroupUnknown = (signed char)0x80;
    if (!m_pAnimationData->HasAnimGroupLayer(0x80)) {
        m_cAnimGroupUnknown = (signed char)0x83;
        if (!m_pAnimationData->HasAnimGroupLayer(0x83)) return;
    }
    MobileActor* pMobile = m_pMobileActor;
    if (pMobile->m_kCurrentSpell.m_ucSourceType != 1) return;
    int iReleaseAction = -1;
    int iStartAction = -1;
    switch (pMobile->m_kCurrentSpell.m_pSpell->m_akEffects[0].m_cRangeType) {
    case 0:
        m_iPlaybackType = 9;
        iReleaseAction = 7;
        iStartAction = 6;
        pMobile->m_kActionData.m_ucPhysicalAttackType = 8;
        break;
    case 1:
        iReleaseAction = 10;
        m_iPlaybackType = iReleaseAction;
        iStartAction = 9;
        pMobile->m_kActionData.m_ucPhysicalAttackType = 9;
        break;
    case 2:
        m_iPlaybackType = 11;
        pMobile->m_kActionData.m_ucPhysicalAttackType = 10;
        iReleaseAction = 13;
        iStartAction = 12;
        if (m_pMobileActor->m_cActorType == 1 && m_pMobileActor->m_kActionData.m_pTarget->m_cActorType != 0) {
            if (TES3_Rand(0) % 100 < g_pWorldController->GetGameSettingValue(GMST_iVoiceAttackOdds)) m_pMobileActor->PlayVoiceover(5);
        }
        break;
    }
    m_pAnimationData->m_fWeaponSpeed = 1.0f;
    if (m_cAnimGroupUnknown == (signed char)0x80) {
        m_fStartTime = m_pAnimationData->GetActionTiming(0x80, iStartAction);
        if (iReleaseAction != -1) m_fHitTiming = m_pAnimationData->GetActionTiming(m_cAnimGroupUnknown, iReleaseAction);
    } else {
        float fStart = m_pAnimationData->GetActionTiming(m_cAnimGroupUnknown, 0);
        m_fStartTime = fStart;
        if (iReleaseAction != -1) m_fHitTiming = m_pAnimationData->m_asApproxRootTravelDistances[0x83] + fStart;
    }
    m_pMobileActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_CASTING;
    m_pMobileActor->m_kActionData.m_fSwingTimer = 0.0f;
}
