// TES3::MobileActor.
#include <game/mobile.h>
#include <game/world_controller.h>

float MobileActor::GetFatigueTerm() {
    float fMax = g_pWorldController->GetFloatGameSetting(GMST_fFatigueBase);
    float fFraction = 1.0f - m_kFatigue.GetNormalized();
    float fTerm = fMax - g_pWorldController->GetFloatGameSetting(GMST_fFatigueMult) * fFraction;
    if (fTerm < 0.0f) fTerm = 0.0f;
    return fTerm;
}
