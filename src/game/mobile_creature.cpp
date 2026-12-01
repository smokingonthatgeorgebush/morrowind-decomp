// TES3::MobileCreature: a creature in the world.
#include <game/mobile.h>
#include <game/world_controller.h>

float MobileCreature::CalculateWalkSpeed() {
    float fSpeed = g_pWorldController->GetFloatGameSetting(GMST_fMinWalkSpeedCreature);
    Statistic* pSpeed = &m_akAttributes[ATTRIBUTE_SPEED];
    float fRange = g_pWorldController->GetFloatGameSetting(GMST_fMaxWalkSpeedCreature) - g_pWorldController->GetFloatGameSetting(GMST_fMinWalkSpeedCreature);
    float fFactor = pSpeed->GetCurrent() * 0.01f;
    fSpeed = fFactor * fRange + fSpeed;
    if (fSpeed < 0.0f || m_kEncumbrance.GetCurrent() > m_kEncumbrance.GetBase()) return 0.0f;
    return fSpeed;
}
