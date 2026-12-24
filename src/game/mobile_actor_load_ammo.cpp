// Putting the readied ammunition on the readied weapon.
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/projectile_manager.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// Creates the projectile for the readied ammunition, or gives the one there is
// the readied weapon, and hangs its node on the arrow bone. Working name.
void MobileActor::LoadReadiedAmmo() {   // 0x005280f0
    if (m_pReadiedWeapon) {
        if (!m_pArrowBone) {
            ResolveArrowBone();
            if (!m_pArrowBone) ReportWarning("ArrowBone missing on actor \"%s\"\r\n", m_pReference->GetObjectID());
        }
        if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) m_kActionData.m_pNockedProjectile = 0;
        if (!m_kActionData.m_pNockedProjectile && m_pReadiedAmmo && HasUsableAmmo()) {
            ProjectileManager* pManager = g_pWorldController->m_pMobManager->m_pProjectileManager;
            m_kActionData.m_pNockedProjectile = pManager->CreateProjectile((Object*)m_pReadiedAmmo->m_pObject, this);
        } else if (m_kActionData.m_pNockedProjectile) {
            m_kActionData.m_pNockedProjectile->m_pFiringWeapon = (Weapon*)m_pReadiedWeapon->m_pObject;
        }
        if (m_kActionData.m_pNockedProjectile && m_pArrowBone) {
            if (m_kActionData.m_pNockedProjectile->m_pReference) m_pArrowBone->AttachChild(m_kActionData.m_pNockedProjectile->m_pReference->GetSceneGraphNode(), true);
            m_pArrowBone->UpdateProperties();
            m_pArrowBone->UpdateEffects();
        }
    }
}
