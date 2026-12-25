// TES3::MobileActor: carrying out what ForceSpellCast started.
#include <game/actor_animation_controller.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

// Turns to the target, puts the weapon away, readies the spell and casts it,
// one step at a time. The cast cannot fail.
void MobileActor::UpdateForcedCast() {   // 0x0052f830
    m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_FORCED_CAST);
    MobileActor* pTarget = m_kActionData.m_pTarget;
    if (pTarget && !TurnTowards(pTarget->GetReferencePosition(), 15.0f, false)) return;
    unsigned char& rucState = m_kActionData.m_ucAnimStateAttack;
    if (GetFlagWeaponDrawn()) {
        rucState = ATTACK_STATE_UNREADYING_WEAPON;
    } else if (rucState != ATTACK_STATE_UNREADYING_WEAPON) {
        if (!GetFlagSpellReadied()) {
            rucState = ATTACK_STATE_READYING_MAGIC;
        } else if (rucState != ATTACK_STATE_READYING_MAGIC) {
            if (rucState != ATTACK_STATE_CASTING && rucState != ATTACK_STATE_CASTING_FOLLOW && rucState == ATTACK_STATE_READY) {
                GetAnimationController()->StartCastAnimation();
                MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(
                    g_pWorldController->m_pMagicInstanceController->ActivateSpell(GetReference(), 0, &m_kCurrentSpell));
                pInstance->m_fOverrideCastChance = 100.0f;
                if (m_kActionData.m_pTarget) pInstance->m_pTarget = m_kActionData.m_pTarget->m_pReference;
            } else if (rucState == ATTACK_STATE_IDLE || rucState == ATTACK_STATE_WAIT) {
                m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_UNDECIDED);
                rucState = ATTACK_STATE_UNREADYING_MAGIC;
                SetCurrentMagicFromSourceCombo(0, 0);
                m_cReturnStage = COMBAT_RETURN_START;
            }
        }
    }
}
