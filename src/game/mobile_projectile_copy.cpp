// MobileProjectile: a copy of a projectile in flight.
#include <game/data_handler.h>
#include <game/mobile_active.h>
#include <game/object.h>

static inline bool HasFlag(const MobileObject& kMobile, int iBit) { return (kMobile.m_uiActorFlags >> iBit) & 1; }

// The copy gets a reference of its own, with the same record and enchantment.
MobileProjectile::MobileProjectile(const MobileProjectile& kOther) {   // 0x00572420
    JumpingFalling(false);
    m_uiActorFlags &= ~8;
    EnterLeaveSimulation(IsInSimulation(&kOther) && kOther.m_pReference && kOther.m_pReference->GetDisabled()
                             ? false : IsInSimulation(&kOther));
    if (HasFlag(kOther, 4)) SetUseAirPhysicsFlag();
    if (HasFlag(kOther, 5)) SetCollisionActive();
    m_fDamage = kOther.m_fDamage;
    m_fAttackSwing = kOther.m_fAttackSwing;
    m_fInitialSpeed = kOther.m_fInitialSpeed;
    m_fUnknown94 = kOther.m_fUnknown94;
    m_fAnimTime = kOther.m_fAnimTime;
    m_pFiringActor = kOther.m_pFiringActor;
    m_pFiringWeapon = kOther.m_pFiringWeapon;
    *(NiPoint3*)m_afPositionAtLastLightUpdate = *(const NiPoint3*)kOther.m_afPositionAtLastLightUpdate;
    *(NiPoint3*)m_afVelocity = *(const NiPoint3*)kOther.m_afVelocity;
    m_ucFlagExpire = false;
    Reference* pOtherReference = kOther.m_pReference;
    Object* pRecord = (Object*)pOtherReference->m_pBaseObject;
    NiPoint3 kPosition;
    NiPoint3 kOrientation;
    kPosition = pOtherReference->m_kPosition;
    kOrientation = pOtherReference->m_kOrientation;
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    Reference* pReference = pData->CreateReference(pRecord, &kPosition, &kOrientation);
    if (pRecord->GetEnchantment()) {
        Object* pNewRecord = (Object*)pReference->m_pBaseObject;
        pNewRecord->SetEnchantment(pRecord->GetEnchantment());
    }
    SetReference((BaseObject*)pReference);
    pReference->SetMobile(this);
}
