// MobileActor: the readied weapon's damage range for the current attack.
#include <game/mobile.h>
#include <game/weapon.h>

int MobileActor::GetWeaponAttackMin() {
    if (m_pReadiedWeapon) {
        switch (m_kActionData.m_ucPhysicalAttackType) {
        case 1:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucSlashMin;
        case 3:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucThrustMin;
        case 2:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMin;
        case 4:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMin;
        }
    }
    return 0;
}

int MobileActor::GetWeaponAttackMax() {
    if (m_pReadiedWeapon) {
        switch (m_kActionData.m_ucPhysicalAttackType) {
        case 1:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucSlashMax;
        case 3:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucThrustMax;
        case 2:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMax;
        case 4:
            return ((Weapon*)m_pReadiedWeapon->m_pObject)->m_ucChopMax;
        }
    }
    return 0;
}
