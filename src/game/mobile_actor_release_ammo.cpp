// TES3::MobileActor: using up ammunition and thrown weapons.
#include <stdlib.h>
#include <game/animation_data.h>
#include <game/inventory_data.h>
#include <game/mobile_actor_base.h>
#include <game/ui.h>
#include <game/weapon.h>
#include <game/world_controller.h>

void UpdateInventoryCharacterImage(int iForce);                          // 0x005cd2a0
void UI_SetMultiFillBar(int i1, int i2, float f1, float f2, float f3);   // 0x005f5410

static inline int GetLastUsedAmmoCount(MobilePlayer* pPlayer) { return pPlayer->m_iLastUsedAmmoCount; }
static inline void SetLastUsedAmmoCount(MobilePlayer* pPlayer, int iCount) { pPlayer->m_iLastUsedAmmoCount = iCount; }
static inline Reference* GetFirstPersonReference(MobilePlayer* pPlayer) { return pPlayer->m_pFirstPersonReference; }

// Takes one from the readied ammunition. After the last one a thrown weapon
// leaves the hand; others than the player ready their next best ammunition.
// NOT MATCHING YET (0x00528200): ours keeps 0 in ebp for the whole function, the
// original writes it out each time. The code is the same otherwise. Tried
// getters and setters for every field, other tests against zero and other forms
// of GetActorBase (about 2500 variants).
void MobileActor::ReleaseNockedProjectile() {
    if ((unsigned short)m_sReadiedAmmoCount > 0) {
        m_sReadiedAmmoCount--;
        if (m_pReadiedAmmo != m_pReadiedWeapon && (MobileActor*)g_pWorldController->GetMobilePlayer() == this) {
            SetLastUsedAmmoCount(g_pWorldController->GetMobilePlayer(),
                GetLastUsedAmmoCount(g_pWorldController->GetMobilePlayer()) - 1);
        }
    }
    if (m_cActorType == 2 && m_pReadiedAmmo) {
        g_pWorldController->m_pInventoryData->SetItemTileCount(m_pReadiedAmmo->m_pObject, 1);
    }
    if (m_pReadiedAmmo) {
        GetActorBaseInline()->m_kInventory.RemoveItemCount(this, m_pReadiedAmmo->m_pObject, m_pReadiedAmmo->m_pItemData, 1, false);
    }
    if (m_sReadiedAmmoCount == 0) {
        if (m_pReadiedAmmo == m_pReadiedWeapon) {
            m_pReadiedWeapon = 0;
            if (m_pReadiedAmmo) {
                GetActorBaseInline()->UnequipItem(m_pReadiedAmmo->m_pObject, true, this, true, m_pReadiedAmmo->m_pItemData);
            }
            if (m_cActorType == 2) {
                m_pReference->DetachWeaponNodes(true);
                UI_SetCurrentMagicIcon(0);
                UI_SetMultiFillBar(1, 1, 1.0f, 0.5f, 0.5f);
                g_pWorldController->GetMobilePlayer()->GetReference()->GetAttachedAnimationData()->UpdateTextKeys(0);
                GetFirstPersonReference(g_pWorldController->GetMobilePlayer())->GetAttachedAnimationData()->UpdateTextKeys(0);
                UpdateInventoryCharacterImage(0);
                UI_UpdateInventoryWindowTitle();
            } else {
                m_uiActorFlags &= ~MOBILE_FLAG_WEAPON_DRAWN;
            }
            m_pReadiedAmmo = 0;
        } else {
            if (m_pReadiedAmmo) {
                GetActorBaseInline()->UnequipItem(m_pReadiedAmmo->m_pObject, true, this, true, m_pReadiedAmmo->m_pItemData);
            }
            if (m_cActorType != 2) {
                ItemStack* pBest = GetActorBaseInline()->m_kInventory.FindBestAmmo((Weapon*)m_pReadiedWeapon->m_pObject);
                if (pBest) {
                    EquipmentStack* pEquipped = 0;
                    GetActorBaseInline()->EquipItem(pBest->m_pObject, 0, &pEquipped, this);
                    m_pReadiedAmmo = pEquipped;
                    m_sReadiedAmmoCount = abs(pBest->m_iCount);
                    return;
                }
            }
            m_pReadiedAmmo = 0;
        }
    }
}
