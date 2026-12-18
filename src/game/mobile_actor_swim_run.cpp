// TES3::MobileActor: running while swimming.
#include <game/mobile.h>
#include <game/world_controller.h>
#include <game/game_setting.h>
#include <game/skill.h>

float MobileActor::CalculateSwimRunSpeed() {   // 0x00527130
    float fWalkSpeed = CalculateWalkSpeed();
    float fAthletics = GetSkillValue(SKILL_ATHLETICS);
    float fBonus = g_pWorldController->GetFloatGameSetting(GMST_fAthleticsRunBonus) * fAthletics * 0.01f;
    float fRunSpeed = (g_pWorldController->GetFloatGameSetting(GMST_fBaseRunMultiplier) + fBonus) * fWalkSpeed;
    float fSpeed = fRunSpeed * (m_aiEffectAttributes[EFFECT_ATTRIBUTE_SWIFT_SWIM] * 0.01f + 1.0f);
    float fSwimAthletics = GetSkillValue(SKILL_ATHLETICS);
    float fSwimBonus = g_pWorldController->GetFloatGameSetting(GMST_fSwimRunAthleticsMult) * fSwimAthletics * 0.01f;
    return (g_pWorldController->GetFloatGameSetting(GMST_fSwimRunBase) + fSwimBonus) * fSpeed;
}
