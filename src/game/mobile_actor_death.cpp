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

void MobileActor::OnDeath() {   // 0x00523aa0
    ProcessCommittedCrimes();
    if (ShouldBodyFloat(this)) WaterImpact(true);
    if (!GetMovementSwimming() && !GetMovementBit(13)) g_pWorldController->m_pMobManager->RemoveMob(m_pReference);
    if (m_cUnknown224 == 3) {
        m_pReference->SetActionFlag(ACTION_FLAG_ON_MURDER);
        m_cUnknown224 = -1;
    }
    if (GetMovementSwimming() && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FLOATING_UP) {
        m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_CORPSE_FLOATING_UP);
        m_sGreetDuration = (short)g_pWorldController->GetGameSettingValue(GMST_iGreetDuration);
        if (m_cActorType == 2) { MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer(); pPlayer->m_uiActorFlags |= 0x8000; }
    } else if (GetMovementBit(13) && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FALLING) {
        m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_CORPSE_FALLING);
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
    if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FLOATING_UP
        && m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FALLING) m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_UNDECIDED;
    m_kActionData.m_usLastBarterHoursPassed = (unsigned short)(g_pWorldController->m_pGvarDaysPassed->m_fValue * 24.0f
        + g_pWorldController->m_pGvarGameHour->m_fValue);
    m_kActionData.m_sFightAttrCombatChange = 0;
    m_kActionData.m_sDispositionCombatChange = 0;
    m_kActionData.m_kLastPositionBeforeCombat = NiPoint3::ZERO;
    m_kActionData.m_kWalkDestination = NiPoint3::ZERO;
    m_kActionData.SetTarget(0, 0);
    m_kActionData.SetHitTarget(0, 0);
    m_kActionData.SetAttackSwing(0.0f);
    m_kActionData.SetSwingTimer(0.0f);
    m_kActionData.SetPhysicalDamage(0.0f);
    m_kActionData.SetBlockingState(0);
    m_kActionData.SetAnimGroupStunEffect(0xFF);
    m_kActionData.SetPhysicalAttackType(0);
    m_kActionData.SetAnimGroupBlocking(0xFF);
    m_kActionData.SetAnimSectionCurrentAction(0);
    m_pReference->SetActionFlag(ACTION_FLAG_ON_DEATH);
    g_pWorldController->m_pVFXManager->RemoveForReference(m_pReference);
    g_pWorldController->m_pMagicInstanceController->RetireMagicCastedByActor(m_pReference);
    g_pWorldController->m_pPlayerKills->RecordKill(this);
    if (m_kActionData.m_cAIBehaviorState != AI_BEHAVIOR_CORPSE_FLOATING_UP) ResetCollisionGroup();
    SetActorFlag40(false);
}
