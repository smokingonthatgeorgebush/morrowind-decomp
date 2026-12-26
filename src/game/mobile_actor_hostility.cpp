// MobileActor: who is an enemy, and getting hurt.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

bool MobileActor::CountsHitAsHostile(MobileActor* pAttacker) {
    if (m_cActorType == 2 && pAttacker->m_cActorType != 2) {
        if (GetFriendlyActorList()->Contains(pAttacker) && pAttacker->m_cFriendlyFireHitCount < 4) {
            if (pAttacker->m_cFriendlyFireHitCount++ < 3) return false;
        }
        return true;
    }
    return GetTargetActorList()->Contains(pAttacker) ? true : false;
}

void MobileActor::TakeDamage(float fDamage, bool bIsPlayerAttack) {
    if (IsDyingOrDeadAnim()) return;
    if (m_cActorType == 2 && (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_GOD_MODE)) return;
    HitStunTestAndReportCrime(fDamage, ApplyHealthDamage(fDamage, bIsPlayerAttack, true, true));
}

bool MobileActor::PickNewTarget() {
    m_kActionData.SetTarget(0, 0);
    IteratedList::Node* pCursor = GetTargetActorList()->m_pCursor;
    for (IteratedList::Node* p = GetTargetActorList()->GetFirst(); p; p = GetTargetActorList()->GetNext()) {
        MobileActor* pActor = (MobileActor*)p->m_pData;
        if (IsValidCombatTarget(pActor, true)) {
            m_kActionData.SetTarget(pActor, 0);
            break;
        }
    }
    GetTargetActorList()->m_pCursor = pCursor;
    return m_kActionData.m_pTarget ? true : false;
}
