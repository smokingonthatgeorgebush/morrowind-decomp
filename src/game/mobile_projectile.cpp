// TES3::MobileProjectile: what a projectile does when it hits something.
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/water_controller.h>

bool MobileProjectile::OnWaterCollision(int iCollision) {
    Collision* pCollision = &m_pCollisions[iCollision];
    FUN_00573670(pCollision);
    g_pDataHandler->m_pWaterController->CreateRipple(pCollision->m_afObjectPosition[0], pCollision->m_afObjectPosition[1], 1.0f, 1.0f, false);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileProjectile::OnTerrainCollision(int iCollision) {
    FUN_00573670(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}

bool MobileProjectile::OnObjectCollision(int iCollision, bool bUnknown) {
    if (bUnknown) return false;
    FUN_00573670(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}
