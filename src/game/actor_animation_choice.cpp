// ActorAnimationController: which idle and which death to play.
#include <game/actor_animation_controller.h>
#include <game/anim_group.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/world_controller.h>

// A readied crossbow, sneaking, swimming and a readied spell have an idle of
// their own. bExact: iIdle is used as it is, not for the weapon in hand.
void ActorAnimationController::PlayIdle(int iIdle, bool bExact) {   // 0x0053ded0
    if (m_pMobileActor->m_pReadiedWeapon && m_pMobileActor->m_pReadiedWeapon->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_WEAPON
        && ((Weapon*)m_pMobileActor->m_pReadiedWeapon->m_pObject)->m_cWeaponType == 10 && m_pMobileActor->GetFlagWeaponDrawn()) {
        m_ucUnknown99 = ANIM_GROUP_IDLE_CROSSBOW;
    } else if (m_pMobileActor->GetMovementBit(10) && m_pAnimationData->HasAnimGroupLayer(ANIM_GROUP_IDLE_SNEAK)) {
        m_ucUnknown99 = ANIM_GROUP_IDLE_SNEAK;
    } else if (m_pMobileActor->Is3rdPerson() && m_pMobileActor->GetMovementBit(11)
               && m_pAnimationData->HasAnimGroupLayer(ANIM_GROUP_IDLE_SWIM)) {
        m_ucUnknown99 = ANIM_GROUP_IDLE_SWIM;
    } else if (m_pMobileActor->GetFlagSpellReadied()) {
        m_ucUnknown99 = ANIM_GROUP_IDLE_SPELL;
    } else if ((unsigned char)iIdle == 0xFF) {
        m_ucUnknown99 = ANIM_GROUP_IDLE;
    } else if (bExact) {
        m_ucUnknown99 = iIdle;
    } else {
        m_ucUnknown99 = m_pMobileActor->GetWeaponTypeGroup() + iIdle;
    }
    if (!m_pAnimationData->HasAnimGroupLayer(m_ucUnknown99)) {
        m_ucUnknown99 = iIdle;
        if (!m_pAnimationData->HasAnimGroupLayer(iIdle)) m_ucUnknown99 = ANIM_GROUP_IDLE;
    }
    m_bTurning = bExact;
}

// Nothing to do when a death is already playing.
void ActorAnimationController::OnActorDeath() {   // 0x0053f120
    switch (m_pMobileActor->m_kActionData.m_ucAnimGroupCurrentAction) {
    case ANIM_GROUP_DEATH_1:
    case ANIM_GROUP_DEATH_2:
    case ANIM_GROUP_DEATH_3:
    case ANIM_GROUP_DEATH_4:
    case ANIM_GROUP_DEATH_5:
    case ANIM_GROUP_DEATH_KNOCK_DOWN:
    case ANIM_GROUP_DEATH_KNOCK_OUT:
    case ANIM_GROUP_SWIM_DEATH:
    case ANIM_GROUP_SWIM_DEATH_2:
    case ANIM_GROUP_SWIM_DEATH_3:
    case ANIM_GROUP_SWIM_DEATH_KNOCK_DOWN:
    case ANIM_GROUP_SWIM_DEATH_KNOCK_OUT:
        return;
    }
    if (m_pMobileActor->GetMovementBit(11)) {
        if (m_pMobileActor->IsKnockedDown()) {
            m_ucUnknown98 = ANIM_GROUP_SWIM_DEATH_KNOCK_DOWN;
        } else if (m_pMobileActor->IsKnockedOut()) {
            m_ucUnknown98 = ANIM_GROUP_SWIM_DEATH_KNOCK_OUT;
        } else {
            int iRoll = TES3_Rand(0) % 99;
            if (iRoll < 33) m_ucUnknown98 = ANIM_GROUP_SWIM_DEATH_3;
            else if (iRoll < 66) m_ucUnknown98 = ANIM_GROUP_SWIM_DEATH_2;
            else m_ucUnknown98 = ANIM_GROUP_SWIM_DEATH;
            if (!m_pAnimationData->HasAnimGroupLayer(m_ucUnknown98)) m_ucUnknown98 = ANIM_GROUP_SWIM_DEATH;
        }
    } else {
        if (m_pMobileActor->IsKnockedDown()) {
            m_ucUnknown98 = ANIM_GROUP_DEATH_KNOCK_DOWN;
        } else if (m_pMobileActor->IsKnockedOut()) {
            m_ucUnknown98 = ANIM_GROUP_DEATH_KNOCK_OUT;
        } else {
            int iRoll = TES3_Rand(0) % 100;
            if (iRoll < 20) m_ucUnknown98 = ANIM_GROUP_DEATH_5;
            else if (iRoll < 40) m_ucUnknown98 = ANIM_GROUP_DEATH_4;
            else if (iRoll < 60) m_ucUnknown98 = ANIM_GROUP_DEATH_3;
            else if (iRoll < 80) m_ucUnknown98 = ANIM_GROUP_DEATH_2;
            else m_ucUnknown98 = ANIM_GROUP_DEATH_1;
        }
    }
    if (m_pMobileActor->m_cActorType == 2) {
        m_pMobileActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_DYING;
        m_pAnimationData = m_pMobileActor->GetAnimationAttachment();
        g_pWorldController->m_pMagicInstanceController->m_bFlagNoProcess = true;
    }
    if (!m_pAnimationData->HasAnimGroupLayer(m_ucUnknown98)) m_ucUnknown98 = ANIM_GROUP_DEATH_1;
    m_pMobileActor->m_kActionData.m_ucAnimGroupCurrentAction = m_ucUnknown98;
}
