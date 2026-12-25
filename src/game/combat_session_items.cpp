// CombatSession: looking through the inventory.
#include <game/anim_group.h>
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/alchemy.h>
#include <game/weapon.h>

bool CombatSession::FindAmmoFor(const WeaponStats* pWeapon) {
    bool bFound = false;
    if (!pWeapon) return false;
    if (pWeapon->m_cWeaponType >= 11 && pWeapon->m_cWeaponType < 12) return true;
    m_iAmmoDamage = 0;
    int iAmmoType = -1;
    IteratedList* pStacks = m_pActor->GetItemStacks();
    IteratedList::Node* pCursor = pStacks->m_pCursor;
    for (IteratedList::Node* p = pStacks->GetFirst(); p && !bFound; p = pStacks->GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == 'OMMA') iAmmoType = ((Weapon*)pStack->m_pObject)->m_cWeaponType;
        switch (iAmmoType) {
        case 13:
            if (pWeapon->m_cWeaponType == 10) {
                bFound = true;
                m_iAmmoDamage = ((Weapon*)pStack->m_pObject)->m_ucChopMax;
            }
            break;
        case 12:
            if (pWeapon->m_cWeaponType == 9) {
                bFound = true;
                m_iAmmoDamage = ((Weapon*)pStack->m_pObject)->m_ucChopMax;
            }
            break;
        }
    }
    pStacks->m_pCursor = pCursor;
    return bFound;
}

bool CombatSession::CanUseLauncher(const EquipmentStack* pStack) {
    bool bResult = false;
    if (m_iSelectedAction == COMBAT_ACTION_MARKSMAN || (m_iSelectedAction > COMBAT_ACTION_HAND_TO_HAND && m_iSelectedAction <= COMBAT_ACTION_CAST_ON_TARGET)) return false;
    if (pStack) {
        unsigned char ucGroup = g_aucWeaponTypeAnimationGroups[((Weapon*)pStack->m_pObject)->m_cWeaponType];
        if (ucGroup >= ANIM_GROUP_THROW_WEAPON && ucGroup <= ANIM_GROUP_WEAPON_ONE_HAND) bResult = true;
    }
    return bResult;
}
