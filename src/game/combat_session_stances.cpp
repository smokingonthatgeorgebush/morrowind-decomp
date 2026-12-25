// CombatSession: getting hands, potions and magic ready.
#include <game/combat_session.h>
#include <game/reference.h>
#include <game/world_controller.h>

int CombatSession::ReadyWeapon(MobileActor* pActor) {
    if (pActor->GetActorBit(14)) {
        pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_UNREADYING_MAGIC;
        return 0;
    }
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_UNREADYING_MAGIC) return 0;
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_READYING_WEAPON) return 0;
    if (pActor->IsWeaponAnimNotCreatureAttack() && !pActor->GetActorBit(13) && pActor->m_pReadiedWeapon) {
        pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_READYING_WEAPON;
        return 0;
    }
    return 1;
}

int CombatSession::DrinkPotion(MobileActor* pActor) {
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_WAIT) pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_IDLE) {
        ItemStack* pStack = ((CombatSession*)pActor->m_pCombatSession)->m_pBestPotion;
        if (pStack->m_pVariables) pActor->UseItem(pStack->m_pObject, pStack->m_pVariables->m_pData[0]);
        else pActor->UseItem(pStack->m_pObject, 0);
        return 1;
    }
    return 0;
}

int CombatSession::ReadyMagic(MobileActor* pActor) {
    if (pActor->GetActorBit(13)) {
        pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_UNREADYING_WEAPON;
        return 0;
    }
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_UNREADYING_WEAPON) return 0;
    if (!pActor->GetActorBit(14)) pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_READYING_MAGIC;
    return pActor->m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_READYING_MAGIC;
}

int CombatSession::PutAwayWeaponAndShield(MobileActor* pActor) {
    if (pActor->GetActorBit(13)) {
        pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_UNREADYING_WEAPON;
        pActor->SetReadiedWeapon(0);
        return 0;
    }
    if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_UNREADYING_WEAPON) return 0;
    if (pActor->m_pReadiedShield) {
        pActor->m_pReference->UpdateShield();
        pActor->m_pReadiedShield = 0;
    }
    return 1;
}

int CombatSession::ReadyFists(MobileActor* pActor) {
    bool bSwitch = pActor->m_pReadiedWeapon || (pActor->IsWeaponAnimNotCreatureAttack() && !pActor->GetActorBit(13));
    if (bSwitch) {
        pActor->SetReadiedWeapon(0);
        pActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_READYING_WEAPON;
        return 0;
    }
    return 1;
}

int CombatSession::RetargetPlayer(MobileActor* pActor) {
    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
    if (pPlayer->GetFlagInCombat() && !pPlayer->IsDyingOrDeadAnim()
        && pPlayer->GetTargetActorList()->Contains(pActor)) {
        pActor->m_kActionData.SetTarget(pPlayer, 0);
        return 1;
    }
    return 0;
}
