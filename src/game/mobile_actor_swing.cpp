// TES3::MobileActor: what happens around a melee swing.
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/ui.h>
#include <game/weapon.h>
#include <game/world_controller.h>

void CombatPhysicalHitDetection(MobileActor* pActor);                          // 0x00554960
bool CombatHitRoll(MobileActor* pActor, int i1, int i2);          // 0x00555290
bool CombatBlockRoll(MobileActor* pActor);                          // 0x005557f0
void UI_SetMultiFillBar(int i1, int i2, float f1, float f2, float f3);   // 0x005f5410

void MobileActor::StopAlliesFighting() {
    MobileActor* pTarget = m_kActionData.m_pTarget;
    IteratedList* pList = GetFriendlyActorList();
    IteratedList::Node* pCursor = pList->m_pCursor;
    IteratedList::Node* p;
    for (p = pList->GetFirst(); p; p = pList->GetNext()) {
        MobileActor* pFriend = (MobileActor*)p->m_pData;
        if (pFriend && pFriend->GetFlagInCombat()) pFriend->StopCombat(true);
    }
    pList->m_pCursor = pCursor;
    if (pTarget) {
        pList = pTarget->GetFriendlyActorList();
        pCursor = pList->m_pCursor;
        for (p = pList->GetFirst(); p; p = pList->GetNext()) {
            MobileActor* pFriend = (MobileActor*)p->m_pData;
            if (pFriend && pFriend->GetFlagInCombat()) pFriend->StopCombat(true);
        }
        pList->m_pCursor = pCursor;
    }
}

void MobileActor::ResolveSwing() {
    if (m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD && m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DYING) {
        CombatPhysicalHitDetection(this);
        MobileActor* pHit = m_kActionData.m_pHitTarget;
        if (pHit) {
            m_kActionData.SetTarget(pHit, 0);
            if (!m_pReadiedWeapon || ((Weapon*)m_pReadiedWeapon->m_pObject)->m_cWeaponType < 9) {
                if (CombatHitRoll(this, 0, 0)) {
                    CalculateWeaponDamage();
                    if (CombatBlockRoll(this)) {
                        if (pHit == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
                            float fProgress = g_pDataHandler->m_pNonDynamicData->GetSkill(0)->m_afProgressActions[0];
                            g_pWorldController->GetMobilePlayer()->ExerciseSkill(0, fProgress);
                        }
                        m_kActionData.m_bAttackWasBlocked = true;
                        pHit->m_kActionData.m_ucBlockingState = 1;
                        return;
                    }
                } else {
                    m_kActionData.m_fPhysicalDamage = 0.0f;
                    m_kActionData.m_fAttackSwing = 0.0f;
                    m_kActionData.m_bAttackWasBlocked = false;
                    return;
                }
            }
            m_kActionData.m_bAttackWasBlocked = false;
        }
    }
}

void MobileActor::DamageReadiedWeapon() {
    if (m_pReadiedWeapon && m_pReadiedWeapon->m_pItemData && GetActorBit(13)) {
        if (m_cActorType == 2 && (g_pWorldController->m_pMenuController->m_uiGameplayFlags & 4)) return;
        int iDamage = (int)(m_kActionData.m_fPhysicalDamage * g_pWorldController->GetFloatGameSetting(GMST_fWeaponDamageMult));
        if (iDamage <= 0) iDamage = 1;
        m_pReadiedWeapon->m_pItemData->m_iCondition -= iDamage;
        if (m_pReadiedWeapon->m_pItemData->m_iCondition <= 0) {
            m_pReadiedWeapon->m_pItemData->m_iCondition = 0;
            ((Actor*)m_pReference->m_pBaseObject)->UnequipItem(m_pReadiedWeapon->m_pObject, true, this, true,
                                                                m_pReadiedWeapon->m_pItemData);
            UnreadyWeapon();
            m_pReadiedWeapon = 0;
            m_pReference->UpdateShield();
            if (m_cActorType == 2) {
                UI_SetCurrentMagicIcon(0);
                UI_SetMultiFillBar(1, 1, 1.0f, 0.5f, 0.5f);
            }
        }
    }
}
