// MobileActor: taking the readied weapon into the hands.
#include <game/arrow_bone.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/weapon.h>
#include <game/world_controller.h>

void MobileActor::ResolveArrowBone() {   // 0x00527dc0
    RESOLVE_ARROW_BONE(m_pReference)
}

// The animation state and group of an action that is under way. The meaning
// of the numbers is not known yet.
#define IS_IN_ACTION(ucState, ucGroup)                                  \
    (m_kActionData.m_ucAnimStateAttack == ucState ||                    \
     (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_READY && m_kActionData.m_ucAnimGroupCurrentAction == ucGroup))

void MobileActor::OnWeaponEquip() {   // 0x00527eb0
    if (IsDyingOrDeadAnim() || m_kFatigue.GetCurrent() < 0.0f) return;
    if (IS_IN_ACTION(0xE, 0x22)) return;
    if (IS_IN_ACTION(0xF, 0x23)) return;
    m_uiActorFlags = (m_uiActorFlags & ~0x4000) | 0x2000;   // the spell goes, the weapon comes
    if (m_pReadiedWeapon) {
        g_pWorldController->PlayItemUpDownSound(m_pReadiedWeapon->m_pObject, 0, m_pReference);
        switch (m_pReadiedWeapon->m_pObject->m_kObjectType.Get()) {
        case OBJECT_TYPE_WEAPON:
        case OBJECT_TYPE_AMMO:
            if (((Weapon*)m_pReadiedWeapon->m_pObject)->m_cWeaponType >= WEAPON_TYPE_THROWN) {
                m_pReadiedAmmo = m_pReadiedWeapon;
                ResolveArrowBone();
                LoadReadiedAmmo();
            } else {
                m_pReference->AttachWeaponNodes();
                if (m_pReadiedAmmo && ((Weapon*)m_pReadiedWeapon->m_pObject)->m_cWeaponType == WEAPON_TYPE_CROSSBOW) LoadReadiedAmmo();
            }
            break;
        case OBJECT_TYPE_LOCKPICK:
        case OBJECT_TYPE_PROBE:
            m_pReference->AttachWeaponNodes();
            break;
        }
    }
    UpdateOffhand();
}
