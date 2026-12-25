// TES3::MobileProjectile: creation and destruction.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiPoint3.h>

MobileProjectile::MobileProjectile(Reference* pReference, MobileActor* pFiringActor)
    : MobileObject(pReference) {
    pReference->SetMobile(this);
    m_kObjectType.m_iType = 'JRPM';
    JumpingFalling(false);
    m_uiActorFlags = m_uiActorFlags & ~8 | 0x30;
    m_fDamage = 0.0f;
    m_fAttackSwing = 0.0f;
    m_fInitialSpeed = 0.0f;
    m_fUnknown94 = 0.0f;
    m_fAnimTime = 0.0f;
    m_ucFlagExpire = false;
    m_pFiringActor = pFiringActor;
    *(NiPoint3*)m_afPositionAtLastLightUpdate = NiPoint3::ZERO;
    if (pFiringActor && pFiringActor->m_pReadiedWeapon) {
        m_pFiringWeapon = (Weapon*)pFiringActor->m_pReadiedWeapon->m_pObject;
    } else {
        m_pFiringWeapon = 0;
    }
}

MobileProjectile::~MobileProjectile() {
    m_pReference->SetMobile(0);
    delete m_pReference;
    m_pReference = 0;
}
