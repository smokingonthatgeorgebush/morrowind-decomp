// CombatSession: choosing how to swing and dropping actions that can't be done.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/item_data.h>
#include <game/util.h>
#include <game/weapon.h>

// NOT MATCHING YET (0x005373b0): 284 bytes against 282; the order of the array
// zeroing and the roll's register differ. Tried: several array initialisers.
int CombatSession::ChooseAttackDirection() {
    int iRoll = TES3_Rand(0) % 100;
    EquipmentStack* pStack = m_pActor->m_pReadiedWeapon;
    if (!pStack) {
        if (iRoll < 33) return 1;
        return iRoll < 66 ? 2 : 3;
    }
    int aiDirection[3] = {0};
    int aiDamage[3] = {0};
    aiDirection[0] = 1;
    aiDirection[1] = 3;
    aiDirection[2] = 2;
    WeaponStats* pStats = (WeaponStats*)&((Weapon*)pStack->m_pObject)->m_fWeight;
    aiDamage[0] = pStats->m_ucSlashMin + pStats->m_ucSlashMax;
    aiDamage[1] = pStats->m_ucThrustMin + pStats->m_ucThrustMax;
    aiDamage[2] = pStats->m_ucChopMin + pStats->m_ucChopMax;
    // Weakest first.
    for (int i = 0; i < 3; ++i) {
        for (int j = i + 1; j < 3; ++j) {
            if (aiDamage[i] > aiDamage[j]) {
                int iDamage = aiDamage[i];
                aiDamage[i] = aiDamage[j];
                aiDamage[j] = iDamage;
                int iDirection = aiDirection[i];
                aiDirection[i] = aiDirection[j];
                aiDirection[j] = iDirection;
            }
        }
    }
    if (iRoll > 90) return aiDirection[0];
    if (iRoll > 80) return aiDirection[1];
    return aiDirection[2];
}

// NOT MATCHING YET (0x00539410): the original calls CopyFrom out of line
// (0x00539ce0) and so keeps the whole effect; ours inlines it. Moving the copy
// and test into an inline helper changes nothing (292 bytes against 372).
// With CopyFrom only declared the size is right, and what is left is esi and
// edi swapped (this and pWeapon) all through; getters for the fields, the order
// of the cases and other forms of the loop do not change that.
void CombatSession::RecheckAction() {
    if (!m_iSelectedAction) return;
    EquipmentStack* pWeapon = m_pActor->m_pReadiedWeapon;
    switch (m_iSelectedAction) {
    case COMBAT_ACTION_FLEE:
        if (!m_pActor->m_iFlee) {
            MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
            if (pTarget && m_pActor->IsValidCombatTarget(pTarget, true)) m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
        }
        break;
    case COMBAT_ACTION_MARKSMAN:
        if (pWeapon && !FindAmmoFor((WeaponStats*)&((Weapon*)pWeapon->m_pObject)->m_fWeight)) m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
    case COMBAT_ACTION_MELEE:
        if (!pWeapon) m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
        else if (pWeapon->m_pItemData && pWeapon->m_pItemData->m_iCondition <= 0) m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
        break;
    case COMBAT_ACTION_CAST_ON_TARGET: {
        MobileActor* pTarget = m_pActor->m_kActionData.m_pTarget;
        if (pTarget && pTarget->IsUnderwater(64.0f)) m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
    }
    case 6:
        if (m_pActor->m_kActiveMagicEffects.m_uiCount) {
            ActiveMagicEffect kEffect;
            kEffect.Reset();
            for (ActiveMagicEffectNode* p = m_pActor->m_kActiveMagicEffects.m_pHead->m_pNext;
                 p != m_pActor->m_kActiveMagicEffects.m_pHead; p = p->m_pNext) {
                kEffect.CopyFrom(p->m_kData);
                if (kEffect.m_bIsIllegalSummon) {
                    m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
                    break;
                }
            }
        }
    case 4:
    case 8:
        if (m_pActor->m_kMagicka.GetCurrent() == 0.0f || !m_pBestSpell) m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
        break;
    case 9:
    case 10:
        m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
        break;
    }
}
