// What happens to an actor when it dies.
#include <game/animation_data.h>
#include <game/game_setting.h>
#include <game/global_variable.h>
#include <game/kill_counter.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

bool ShouldBodyFloat(MobileActor* pMobile);   // 0x0053b4c0

// The AI states of an actor that died swimming or flying; the corpse keeps
// moving with the water or falls.
const signed char AI_STATE_DEAD_SWIMMING = 14;
const signed char AI_STATE_DEAD_FLYING = 15;

// NOT MATCHING YET (0x00523aa0): right size (758); only the scheduling at the
// end differs. Ours loads m_pReference, 0xFF and the 0x10 argument for
// SetActionFlag before the action-data resets; the original does it after
// them. Tried: a local ActionData pointer (whole block, tail only), inline
// reset helpers at three boundaries, the call target and the stores through
// locals, GetReference(), integer zero stores and moving the target resets.
void MobileActor::OnDeath() {
    ProcessCommittedCrimes();
    if (ShouldBodyFloat(this)) WaterImpact(true);
    if (!GetMovementSwimming() && !GetMovementBit(13)) g_pWorldController->m_pMobManager->RemoveMob(m_pReference);
    if (m_cUnknown224 == 3) {
        m_pReference->SetActionFlag(ACTION_FLAG_ON_MURDER);
        m_cUnknown224 = -1;
    }
    if (GetMovementSwimming() && m_kActionData.m_cAIBehaviorState != AI_STATE_DEAD_SWIMMING) {
        m_kActionData.SetAIBehaviorState(AI_STATE_DEAD_SWIMMING);
        m_sGreetDuration = (short)g_pWorldController->GetGameSettingValue(GMST_iGreetDuration);
        if (m_cActorType == 2) { MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer(); pPlayer->m_uiActorFlags |= 0x8000; }
    } else if (GetMovementBit(13) && m_kActionData.m_cAIBehaviorState != AI_STATE_DEAD_FLYING) {
        m_kActionData.SetAIBehaviorState(AI_STATE_DEAD_FLYING);
        if (m_cActorType == 2) { MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer(); pPlayer->m_uiActorFlags |= 0x8000; }
    }
    for (unsigned short i = 0; i < m_kListTargetActors.m_uiCount; i++) {
        IteratedList::Node* pNode = m_kListTargetActors.GetAt(i);
        if (pNode && pNode->m_pData) ((MobileActor*)pNode->m_pData)->NotifyActorDeadOrDestroyed(this);
    }
    StopCombat(true);
    IteratedList* pFriends = &m_kListFriendlyActors;
    if (pFriends) {
        for (unsigned short i = 0; i < m_kListFriendlyActors.m_uiCount; i++) {
            IteratedList::Node* pNode = pFriends->GetAt(i);
            if (pNode && pNode->m_pData) ((MobileActor*)pNode->m_pData)->m_kListFriendlyActors.RemoveData(this);
        }
        pFriends->RemoveAll();
    }
    // The face freezes at a random point of talking or blinking.
    AnimationData* pAnimData = m_pReference->GetAttachedAnimationData();
    if (pAnimData) {
        int iRandom = TES3_Rand(0) % 100;
        float fPhase = iRandom * 0.01f;
        if (iRandom & 1) pAnimData->SetHeadMorphPhase(0, fPhase);
        else pAnimData->SetHeadMorphPhase(1, fPhase);
    }
    if (m_kActionData.m_cAIBehaviorState != AI_STATE_DEAD_SWIMMING
        && m_kActionData.m_cAIBehaviorState != AI_STATE_DEAD_FLYING) m_kActionData.m_cAIBehaviorState = -1;
    m_kActionData.m_usLastBarterHoursPassed = (unsigned short)(g_pWorldController->m_pGvarDaysPassed->m_fValue * 24.0f
        + g_pWorldController->m_pGvarGameHour->m_fValue);
    m_kActionData.m_sFightAttrCombatChange = 0;
    m_kActionData.m_sDispositionCombatChange = 0;
    m_kActionData.m_kLastPositionBeforeCombat = NiPoint3::ZERO;
    m_kActionData.m_kWalkDestination = NiPoint3::ZERO;
    m_kActionData.SetTarget(0, 0);
    m_kActionData.SetHitTarget(0, 0);
    m_kActionData.m_fAttackSwing = 0.0f;
    m_kActionData.m_fSwingTimer = 0.0f;
    m_kActionData.m_fPhysicalDamage = 0.0f;
    m_kActionData.m_ucBlockingState = 0;
    m_kActionData.m_ucAnimGroupStunEffect = 0xFF;
    m_kActionData.m_ucPhysicalAttackType = 0;
    m_kActionData.m_ucAnimGroupBlocking = 0xFF;
    m_kActionData.m_ucAnimSectionCurrentAction = 0;
    m_pReference->SetActionFlag(ACTION_FLAG_ON_DEATH);
    g_pWorldController->m_pVFXManager->RemoveForReference(m_pReference);
    g_pWorldController->m_pMagicInstanceController->RetireMagicCastedByActor(m_pReference);
    g_pWorldController->m_pPlayerKills->RecordKill(this);
    if (m_kActionData.m_cAIBehaviorState != AI_STATE_DEAD_SWIMMING) ResetCollisionGroup();
    SetActorFlag40(false);
}
