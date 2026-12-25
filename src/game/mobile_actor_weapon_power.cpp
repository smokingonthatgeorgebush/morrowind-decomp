// MobileActor::CalculateWeaponDamage.
#include <game/debug.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/weapon.h>

// Between the weapon's least and most by how far the attack was drawn, then by
// strength and the weapon's condition. Ammunition of the right kind adds its
// own. Bare hands get no more than the first step.
void MobileActor::CalculateWeaponDamage() {   // 0x00556660
    m_kActionData.m_fPhysicalDamage = 0;
    unsigned int uiMin = GetWeaponAttackMin();
    unsigned int uiMax = GetWeaponAttackMax();
    int iAttackType = m_kActionData.m_ucPhysicalAttackType;
    if (iAttackType > 0 && iAttackType <= 4) {
        if (m_pReadiedWeapon) {
            int iAmmoType = ((Weapon*)m_pReadiedWeapon->m_pObject)->GetAmmoType();
            if (iAmmoType != -1 && m_pReadiedAmmo) {
                Weapon* pAmmo = (Weapon*)m_pReadiedAmmo->m_pObject;
                if (pAmmo->m_cWeaponType == iAmmoType) {
                    uiMin += pAmmo->m_ucChopMin;
                    uiMax += pAmmo->m_ucChopMax;
                }
            }
            if (uiMax < uiMin) uiMax = uiMin;
            Statistic* pStrength = &m_akAttributes[ATTRIBUTE_STRENGTH];
            m_kActionData.m_fPhysicalDamage = ((uiMax - uiMin) + m_kActionData.m_fPhysicalDamage) * m_kActionData.m_fAttackSwing + uiMin;
            m_kActionData.m_fPhysicalDamage *= pStrength->GetCurrent() * 0.01f + 0.5f;
            if (m_pReadiedWeapon->m_pItemData) {
                m_kActionData.m_fPhysicalDamage *=
                    (float)m_pReadiedWeapon->m_pItemData->m_iCondition / ((Weapon*)m_pReadiedWeapon->m_pObject)->m_usMaxCondition;
            }
        } else {
            if (uiMax < uiMin) uiMax = uiMin;
            m_kActionData.m_fPhysicalDamage = ((uiMax - uiMin) + m_kActionData.m_fPhysicalDamage) * m_kActionData.m_fAttackSwing + uiMin;
        }
    } else {
        DebugTrace("Unknown attack type!");
    }
}
