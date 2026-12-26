// MobileProjectile: hitting an actor.
#include <list>
#include <stdlib.h>
#include <windows.h>
#include <mmsystem.h>
#include <game/combat_session.h>
#include <game/crime_event.h>
#include <game/item_data.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/mobile_active.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/world_controller.h>

#define GMST_fCombatKODamageMult 0x407
#define GMST_fProjectileThrownStoreChance 0x464

// What a script wants to know of a weapon's hits, and what it is told.
#define HIT_FLAG_WANTS_HITS 4
#define HIT_FLAG_WANTS_ATTEMPTS 8
#define HIT_FLAG_HIT 0x10
#define HIT_FLAG_ATTEMPT 0x20

static inline Reference* ReferenceOf(MobileObject* pMobile) { return pMobile->m_pReference; }
static inline ProcessManager* GetProcessManager(MobManager* pMobManager) { return pMobManager->m_pProcessManager; }

static inline WeaponHitFlags* FindHitFlags(MobileActor* pTarget, MobileProjectile* pProjectile) {
    ItemData* pItemData = ReferenceOf(pTarget)->GetAttachedItemData();
    if (pItemData && pItemData->m_pVariables) return pItemData->m_pVariables->FindHitFlags((Weapon*)pProjectile->m_pReference->m_pBaseObject);
    return 0;
}

// An arrow, bolt or thrown weapon hits something. Shooting at someone who has
// done nothing is a crime, for everyone who noticed.
// NOT MATCHING YET (0x00573860): with another function before it in this file
// and about eight more small getters after the crime (they decide what gets
// inlined), all of it is the same but one register: the vtable of the
// EnterLeaveSimulation call in the weapon case is loaded into edx in the
// original, into eax here. No form of the guards, the switch or that case
// changed it.
void MobileProjectile::OnActorCollision(int iCollision) {   // 0x00573860
    if (!IsActive(this)) return;
    Reference* pHit = m_pCollisions[iCollision].m_pColliderRef;
    if (!pHit) return;
    if (pHit == m_pFiringActor->m_pReference) return;
    if (m_pFiringActor->m_cActorType == ACTOR_TYPE_PLAYER && pHit == ((MobilePlayer*)m_pFiringActor)->m_pFirstPersonReference) return;
    m_ucFlagExpire = true;
    switch (pHit->m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_AMMO:
    case OBJECT_TYPE_WEAPON:
        if (pHit->GetAttachedMobileObject()) {
            CastAreaEnchantment(&m_pCollisions[iCollision]);
            EnterLeaveSimulation(false);
            return;
        }
        break;
    case OBJECT_TYPE_CREATURE:
    case OBJECT_TYPE_NPC: {
        MobileActor* pTarget = (MobileActor*)pHit->GetAttachedMobileObject();
        if (pTarget && IsActive(pTarget)) {
            if (m_pFiringActor->m_cActorType != ACTOR_TYPE_PLAYER && !m_pFiringActor->m_kListTargetActors.Contains(pTarget)) {
                EnterLeaveSimulation(false);
                return;
            }
            if (m_pFiringActor && (!pTarget->GetFlagInCombat() || !m_pFiringActor->GetFlagInCombat())) {
                pTarget->AlertAlliesAgainst(pTarget, m_pFiringActor);
            }
            int iTargetState = pTarget->GetFriendsState224();
            if (m_pFiringActor && m_pFiringActor->GetFriendsState224() != 2 && iTargetState == -1) {
                MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
                if (pTarget->m_cActorType && m_pFiringActor->m_kListFriendlyActors.Contains(pPlayer)) {
                    pTarget->m_uiActorFlags |= MOBILE_FLAG_ATTACKED;
                }
                pTarget->SetFriendsState224(0);
                m_pFiringActor->SetFriendsState224(1);
                CrimeEvent kCrime;
                kCrime.m_pCriminal = m_pFiringActor;
                kCrime.m_fTimestamp = (float)timeGetTime();
                kCrime.m_iType = CRIME_TYPE_ATTACK;
                kCrime.m_strBountyKey = g_szEmptyString;
                *(NiPoint3*)kCrime.m_afPosition = *m_pFiringActor->GetReferencePosition();
                kCrime.m_pVictim = pTarget;
                if (pTarget->m_cActorType == ACTOR_TYPE_NPC) kCrime.m_pVictimFaction = ((MobileNPC*)pTarget)->m_pNPCInstance->GetFaction();
                if (GetProcessManager(g_pWorldController->m_pMobManager)->DetectAttack(kCrime.m_pCriminal)) {
                    GetProcessManager(g_pWorldController->m_pMobManager)->CheckAlarmRadius(kCrime.m_pCriminal, kCrime.m_pWitnesses);
                }
                if (!GetProcessManager(g_pWorldController->m_pMobManager)->DetectByActor(pTarget, kCrime.m_pCriminal)) {
                    pTarget->m_uiActorFlags |= MOBILE_FLAG_CRITTABLE;
                }
                kCrime.m_pWitnesses->AddTail(pTarget->m_pAIPlanner);
                if (kCrime.m_pWitnesses->m_uiCount) AsStdList(m_pFiringActor->m_kCommittedCrimes).push_back(kCrime);
            }
            if (!pTarget->m_kActionData.m_pTarget) pTarget->m_kActionData.SetTarget(m_pFiringActor, 0);
            m_pFiringActor->m_kActionData.SetHitTarget(pTarget, 0);
            bool bHit = CombatHitRoll(m_pFiringActor, (int)this, 0);
            if (bHit) {
                if (pTarget->GetFlagCrittable() || pTarget->IsKnockedDown() || pTarget->IsKnockedOut()) {
                    m_fDamage *= g_pWorldController->GetFloatGameSetting(GMST_fCombatKODamageMult);
                }
                pTarget->ApplyPhysicalHit(m_pFiringActor, pTarget, m_fDamage, m_fAttackSwing, this, false);
                WeaponHitFlags* pFlags = FindHitFlags(pTarget, this);
                if (pFlags && (pFlags->m_ucFlags & HIT_FLAG_WANTS_HITS)) {
                    pFlags->m_ucFlags = (pFlags->m_ucFlags & ~HIT_FLAG_ATTEMPT) | HIT_FLAG_HIT;
                }
            } else {
                WeaponHitFlags* pFlags = FindHitFlags(pTarget, this);
                if (pFlags && (pFlags->m_ucFlags & HIT_FLAG_WANTS_ATTEMPTS)) pFlags->m_ucFlags |= HIT_FLAG_ATTEMPT;
            }
            pTarget->m_uiActorFlags &= ~MOBILE_FLAG_CRITTABLE;
            Enchantment* pEnchantment = ((Object*)ReferenceOf(this)->m_pBaseObject)->GetEnchantment();
            if (bHit) {
                if (pEnchantment && pEnchantment->m_ucCastType == ENCHANTMENT_CAST_ON_STRIKE) {
                    MagicSourceCombo kSource;
                    kSource.Set(pEnchantment, MAGIC_SOURCE_ENCHANTMENT);
                    EquipmentStack* pStack = new EquipmentStack;
                    pStack->m_pObject = ReferenceOf(this)->m_pBaseObject;
                    pStack->m_pItemData = CreateItemData(ReferenceOf(this)->m_pBaseObject);
                    unsigned int uiSerial = g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(
                        ReferenceOf(m_pFiringActor), pStack, &kSource);
                    delete pStack;
                    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(uiSerial);
                    if (pInstance) {
                        pInstance->Process(0.0f);
                        pInstance->m_pMagicProjectile = this;
                        pInstance->ProjectileHit(&m_pCollisions[iCollision]);
                        pInstance->m_pMagicProjectile = 0;
                    }
                }
            }
            if (bHit) {
                // It may end up with the target, which then can be looted for it.
                if (!pEnchantment && pTarget != g_pWorldController->GetMobilePlayer() && pTarget != m_pFiringActor) {
                    float fChance = g_pWorldController->GetFloatGameSetting(GMST_fProjectileThrownStoreChance);
                    if (rand() * (100.0f / RAND_MAX) <= fChance) {
                        Actor* pActor = pTarget->GetActorBase();
                        if (pActor && pActor->IsActorInstance()) {
                            int iCount = 1;
                            if (ReferenceOf(this)->GetAttachedItemData()) iCount = ReferenceOf(this)->GetAttachedItemData()->m_iCount;
                            pActor->m_kInventory.AddItemByReference(pTarget, ReferenceOf(this), &iCount);
                        }
                    }
                }
            }
        } else {
            EnterLeaveSimulation(false);
            return;
        }
        break;
    }
    }
    EnterLeaveSimulation(false);
}
