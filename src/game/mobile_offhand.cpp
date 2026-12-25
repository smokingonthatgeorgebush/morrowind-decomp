// MobileActor::UpdateOffhand.
#include <float.h>
#include <game/anim_group.h>
#include <game/actor.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/weapon.h>

static inline Actor* GetOwnActor(Reference* pReference) {
    return !pReference ? 0 : (Actor*)pReference->m_pBaseObject;
}

static inline void ReadyShield(MobileActor* pMobile) {
    pMobile->m_pReadiedShield = GetOwnActor(pMobile->m_pReference)->GetEquippedArmorBySlot(8);
    if (pMobile->m_pReadiedShield) pMobile->m_pReference->UpdateEquippedModel();
}

static inline void ReadyLight(MobileActor* pMobile) {
    EquipmentStack* pLight = GetOwnActor(pMobile->m_pReference)->GetEquippedLight();
    pMobile->m_afPositionAtLastLightUpdate[0] = FLT_MAX;
    pMobile->m_afPositionAtLastLightUpdate[1] = FLT_MAX;
    pMobile->m_afPositionAtLastLightUpdate[2] = FLT_MAX;
    pMobile->m_pTorchSlot = pLight;
    if (pLight) pMobile->m_pReference->UpdateEquippedModel();
}

static inline bool HasFlag(unsigned int uiFlags, int iBit) {
    return (uiFlags >> iBit) & 1;
}

static inline bool TakesShield(EquipmentStack* pWeapon) {
    unsigned char ucGroup = g_aucWeaponTypeAnimationGroups[((Weapon*)pWeapon->m_pObject)->m_cWeaponType];
    return ucGroup >= ANIM_GROUP_THROW_WEAPON && ucGroup <= ANIM_GROUP_WEAPON_ONE_HAND;
}

// NOT MATCHING YET (0x0052d5b0): the original keeps the block that clears the
// shield after the weapon test; VC6 puts ours after the spell test (349 bytes
// against 341).
void MobileActor::UpdateOffhand() {
    if (HasFlag(m_uiActorFlags, 13)) {
        if (!m_pReadiedWeapon || !TakesShield(m_pReadiedWeapon)) {
            m_pReadiedShield = 0;
            m_pReference->UpdateShield();
            return;
        }
        if (!m_pReadiedShield) {
            ReadyShield(this);
            if (!m_pReadiedShield && !m_pTorchSlot) ReadyLight(this);
        }
    } else {
        if (HasFlag(m_uiActorFlags, 14)) {
            m_pReadiedShield = 0;
            m_pReference->UpdateShield();
            return;
        }
        if (!m_pTorchSlot) {
            ReadyLight(this);
            if (!m_pTorchSlot && !m_pReadiedShield) ReadyShield(this);
        }
    }
}
