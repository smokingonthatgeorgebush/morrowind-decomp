// TES3::MobileProjectile and MobileSpellProjectile: what a projectile does
// when it hits something.
#include <game/data_handler.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <game/water_controller.h>

bool MobileProjectile::OnWaterCollision(int iCollision) {
    Collision* pCollision = &m_pCollisions[iCollision];
    CastAreaEnchantment(pCollision);
    g_pDataHandler->m_pWaterController->CreateRipple(pCollision->m_afObjectPosition[0], pCollision->m_afObjectPosition[1], 1.0f, 1.0f, false);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileProjectile::OnTerrainCollision(int iCollision) {
    CastAreaEnchantment(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileProjectile::OnObjectCollision(int iCollision, bool bUnknown) {
    if (bUnknown) return false;
    CastAreaEnchantment(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

// The active test MobileActor::IsActive makes, inlined.
//
// NOT MATCHING YET (0x00574da0, 0x00574e40, 0x00574eb0): in all three
// handlers below the original keeps the active flag in al, loads the
// reference into ecx and tests the flag again after the disabled check; VC6
// gives us eax for the reference and spills the flag (3 bytes longer). Same
// issue as AIPackage::SetTargetActorAsFriendIfActive.
static inline bool IsActiveMobile(MobileObject* pMobile) {
    bool bActive = (pMobile->m_uiActorFlags >> 2) & 1;
    if (bActive && pMobile->m_pReference) {
        bool bDisabled = (pMobile->m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

bool MobileSpellProjectile::OnWaterCollision(int iCollision) {
    if (!IsActiveMobile(this)) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    Collision* pCollision = &m_pCollisions[iCollision];
    if (pInstance) pInstance->ProjectileHit(pCollision);
    g_pDataHandler->m_pWaterController->CreateRipple(pCollision->m_afObjectPosition[0], pCollision->m_afObjectPosition[1], 1.0f, 1.0f, false);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileSpellProjectile::OnTerrainCollision(int iCollision) {
    if (!IsActiveMobile(this)) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    if (pInstance) pInstance->ProjectileHit(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileSpellProjectile::OnObjectCollision(int iCollision, bool b) {
    if (!IsActiveMobile(this) || b) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    if (pInstance) pInstance->ProjectileHit(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}
