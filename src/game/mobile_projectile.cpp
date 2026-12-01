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

// NOT MATCHING YET (0x00574e40): the inlined active test keeps its flag in al
// and tests it again after the reference check; ours spills it to the stack.
bool MobileSpellProjectile::OnTerrainCollision(int iCollision) {
    bool bActive = (m_uiActorFlags >> 2) & 1;
    if (bActive && m_pReference) {
        bool bDisabled = (m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    if (!bActive) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
    if (pInstance) pInstance->ProjectileHit(&m_pCollisions[iCollision]);
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
    return true;
}
