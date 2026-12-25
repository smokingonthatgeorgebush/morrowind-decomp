// TES3::MobileProjectile and MobileSpellProjectile: what a projectile does
// when it hits something.
#include <game/data_handler.h>
#include <game/magic_instance.h>
#include <game/mobile_active.h>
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

bool MobileSpellProjectile::OnWaterCollision(int iCollision) {
    if (!IsActive(this)) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    Collision* pCollision = &m_pCollisions[iCollision];
    if (pInstance) pInstance->ProjectileHit(pCollision);
    g_pDataHandler->m_pWaterController->CreateRipple(pCollision->m_afObjectPosition[0], pCollision->m_afObjectPosition[1], 1.0f, 1.0f, false);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileSpellProjectile::OnTerrainCollision(int iCollision) {
    if (!IsActive(this)) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    if (pInstance) pInstance->ProjectileHit(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileSpellProjectile::OnObjectCollision(int iCollision, bool b) {
    if (!IsActive(this) || b) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    if (pInstance) pInstance->ProjectileHit(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}
